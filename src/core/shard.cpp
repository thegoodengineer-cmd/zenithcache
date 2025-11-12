#include "zenith/core/shard.h"

#include <chrono>

namespace zenith {

    Shard::Shard(size_t capacity_bytes)
    : slru_(),
      tlfu_(),
      capacity_(capacity_bytes),
      used_(0) {}


    static TimePoint compute_expiry (std::optional<std::chrono::seconds> ttl) {
        if (!ttl.has_value()) {
            return TimePoint::max();
        }
        return Clock::now() + *ttl;
    }

    bool Shard::set(std::string_view key, std::string_view value,
                    std::optional<std::chrono::seconds> ttl) {
        std::unique_lock lock(mu_);

        auto expires_at = compute_expiry(ttl);
        const size_t new_size = value.size();

        auto it = map_.find(std::string(key));
        if (it != map_.end()) {
            size_t old_size = it->second.size_bytes();
            used_ = used_ - old_size + new_size;

            it->second.value.assign(value.begin(), value.end());
            it->second.expires_at = expires_at;

            // TODO: update SLRU/ TinyLFU later
        } else {
            Entry e;
            e.value.assign(value.begin(), value.end());
            e.expires_at = expires_at;

            used_ += e.size_bytes();
            map_.emplace(std::string(key), std::move(e));

            // TODO: insert into SLRU later
        }

        return true; // always succeed for now

    }

    std::optional<Bytes> Shard::get(std::string_view key) {
        std::unique_lock lock(mu_);

        auto it = map_.find(std::string(key));
        if (it == map_.end()) {
            return std::nullopt;
        }

        auto now = Clock::now();

        if (it->second.expires_at != TimePoint::max() &&
        it->second.expires_at <= now) {
            // expired so removing and treating as miss

            used_ -= it->second.size_bytes();
            map_.erase(it);
            return std::nullopt;
        }

        // TODO: TinyLFU increment + SLRU touch

        return it->second.value;
    }

    bool Shard::del(std::string_view key) {
        std::unique_lock lock(mu_);

        auto it = map_.find(std::string(key));
        if (it == map_.end()) {
            return false;
        }

        used_ -= it->second.size_bytes();
        map_.erase(it);

        // TODO: remove from SLRU

        return true;
    }

    void Shard::sweep_expired() {
        std::unique_lock lock(mu_);

        auto now = Clock::now();
        for (auto it = map_.begin(); it != map_.end(); ) {
            if (it->second.expires_at != TimePoint::max() &&
            it->second.expires_at <= now) {
                used_ -= it->second.size_bytes();
                it = map_.erase(it);

                // TODO: update the SLRU here
            } else {
                ++it;
            }
        }
    }

    size_t Shard::size_bytes() const {
        std::unique_lock lock(mu_);
        return used_;
    }

    void Shard::maybe_evict_under_pressure() {
        //
    }

}