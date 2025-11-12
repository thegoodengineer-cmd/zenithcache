#pragma once
#include <cstdint>
#include <string>
#include <string_view>
#include <chrono>

namespace zenith {
using Bytes = std::string;
using Key = std::string;
using Clock = std::chrono::steady_clock;
using TimePoint = std::chrono::time_point<Clock>;
static constexpr size_t kDefaultValueLimit = (1 << 20); // 1MB
}