#pragma once
#include <string>
#include <string_view>
#include <optional>

namespace zenith {
struct Request {
  std::string cmd;
  std::string key;
  std::optional<std::string> value;
  std::optional<int> ttl_sec;
};

struct Response {
  std::string line;
};

std::optional<Request> parse_line(std::string_view raw);

}