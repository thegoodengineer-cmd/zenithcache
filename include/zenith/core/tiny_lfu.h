#pragma once
#include <vector>
#include <string_view>
#include <cstdint>

namespace zenith {
class TinyLFU {
  public:
    explicit TinyLFU(size_t width = 4096, size_t depth = 4);
    void increment(std::string_view key);
    bool admit(std::string_view candidate, std::string_view victim) const;
    void decay(); // ageing
  private:
    std::vector<uint32_t> table_;
    size_t width_, depth_;
    };
}