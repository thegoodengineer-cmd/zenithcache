#pragma once
#include <optional>
#include <string_view>
#include <chrono>

#include "zenith/common/types.h"

namespace zenith {
  struct SetOptions {
    std::optional<std::chrono::seconds> ttl;
  };

  class KvStore {
    public:
      virtual ~KvStore() = default;
      virtual bool set(std::string_view key, std::string_view value, const SetOptions& opt) = 0;
      virtual std::optional<Bytes> get(std::string_view key) = 0;
      virtual bool del(std::string_view key) = 0;
  };
}