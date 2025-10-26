#pragma once
#include <cstddef>
#include <functional>
#include <string_view>

namespace zenith {
inline size_t shard_id (std::string_view key, size_t num_shards) {
  return std::hash<std::string_view>{}(key) % num_shards;
}
}