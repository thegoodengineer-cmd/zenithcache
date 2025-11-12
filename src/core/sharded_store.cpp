#include "zenith/core/sharded_store.h"

#include <stdexcept>

namespace zenith {

    ShardedStore::ShardedStore(size_t shards, size_t capacity_bytes) {
        if (shards == 0) {
            throw std::invalid_argument("ShardedStore requires at least one shard");
        }

        size_t per_shard = capacity_bytes / shards;
        if (per_shard == 0) {
            per_shard = capacity_bytes;
        }

        shards_.reserve(shards);
        for (size_t i = 0; i < shards; ++i) {
            shards_.push_back(std::make_unique<Shard>(per_shard));
        }
    }

    bool ShardedStore::set(std::string_view key,
                           std::string_view value,
                           const SetOptions& opt) {
        if (shards_.empty()) {
            return false;
        }

        size_t idx = shard_id(key, shards_.size());
        return shards_[idx]->set(key, value, opt.ttl);
    }

    std::optional<Bytes> ShardedStore::get(std::string_view key) {
        if (shards_.empty()) {
            return std::nullopt;
        }

        size_t idx = shard_id(key, shards_.size());
        return shards_[idx]->get(key);
    }

    bool ShardedStore::del(std::string_view key) {
        if (shards_.empty()) {
            return false;
        }

        size_t idx = shard_id(key, shards_.size());
        return shards_[idx]->del(key);
    }

    void ShardedStore::sweep_all() {
        for (auto& shard: shards_) {
            shard->sweep_expired();
        }
    }
}