// one shard: hashmap + TTL + eviction

#pragma once
#include <shared_mutex>
#include <unordered_map>
#include <optional>
#include <chrono>
#include "zenith/core/entry.h"
#include "zenith/core/slru.h"
#include "zenith/core/tiny_lfu.h"


namespace zenith {
class Shard {
  public:
    explicit Shard(size_t capacity_bytes);
    bool set(std::string_view key, std::string_view value, std::optional<std::chrono::seconds> ttl);
    std::optional<Bytes> get(std::string_view key);
    bool del(std::string_view key);
    void sweep_expired();
    size_t size_bytes() const;

   private:
     mutable std::shared_mutex mu_;
     std::unordered_map<std::string, Entry> map_;

     SLRU slru_;
     TinyLFU tlfu_;

     size_t capacity_;
     size_t used_ = 0;

     void maybe_evict_under_pressure();

};
}