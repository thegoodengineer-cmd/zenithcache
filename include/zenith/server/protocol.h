#pragma once
#include <string>
#include <string_view>
#include <optional>

namespace zenith {
struct Request {
  std::string cmd; // "SET", "GET", "DEL"
  std::string key;
  std::optional<std::string> value;
  std::optional<int> ttl_sec; // present if "EX <n>"
};

struct Response {
  std::string line;
};

std::optional<Request> parse_line(std::string_view raw);

}