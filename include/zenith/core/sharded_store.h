#pragma once
#include "zenith/core/kv_store.h"
#include "zenith/core/shard.h"
#include "zenith/util/hash.h"
#include <vector>
#include <memory>

namespace zenith {
class ShardedStore : public KvStore {
  public:
    explicit ShardedStore(size_t shards, size_t capacity_bytes);
    bool set(std::string_view key, std::string_view value, const SetOptions& opt) override;
    std::optional<Bytes> get(std::string_view key) override;
    bool del(std::string_view key) override;
    void sweep_all();
  private:
    std::vector<std::unique_ptr<Shard>> shards_;

};
}
