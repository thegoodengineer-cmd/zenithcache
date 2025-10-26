#pragma once
#include "zenith/common/types.h"

namespace zenith {
struct Entry {
  Bytes value;
  TimePoint expires_at; // {Clock::time_point::max()} => no TTL
  size_t size_bytes() const { return value.size();}
};
}

