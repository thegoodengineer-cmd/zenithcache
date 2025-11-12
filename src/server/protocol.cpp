#include "zenith/server/protocol.h"

#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

namespace zenith {
    static std::string_view trim(std::string_view s) {
        /*
         * remove boundary spaces and CRLF
         */

        size_t start = 0;
        while (start < s.size() &&
                (s[start] == ' ' || s[start] == '\t') ||
                s[start] == '\r' || s[start] == '\n') {
            ++start;
        }

        size_t end = s.size();
        while (end > start &&
                (s[end - 1] == ' ' || s[end - 1] == '\t' ||
                s[end - 1] == '\r' || s[end - 1] == '\n')) {
            --end;
        }

        return s.substr(start, end - start);
    }

    static bool iequals (std::string_view a, std::string_view b) {
        if (a.size() != b.size()) return false;
        for (size_t i = 0; i < a.size(); ++i) {
            char ca = static_cast<char>(std::toupper(static_cast<unsigned char>(a[i])));
            char cb = static_cast<char>(std::toupper(static_cast<unsigned char>(b[i])));
            if (ca != cb) return false;
        }
        return true;
    }

    // splitting into tokens
    static std::vector<std::string_view> split_ws(std::string_view s) {
        std::vector<std::string_view> tokens;
        size_t i = 0;

        while (i < s.size()) {
            while (i < s.size() && (s[i] == ' ' || s[i] == '\t')) {
                ++i;
            }

            if (i >= s.size()) break;

            size_t start = i;
            while (i < s.size() && s[i] != ' ' && s[i] != '\t') {
                ++i;
            }

            tokens.emplace_back(s.substr(start, i - start));
        }

        return tokens;
    }

    // parse TTL for string_view
    static std::optional<int> parse_int(std::string_view sv) {
        if (sv.empty()) return std::nullopt;

        std::string tmp(sv);

        try {
            size_t idx = 0;
            int v = std::stoi(tmp, &idx, 10);
            if (idx != tmp.size()) return std::nullopt;
            if (v < 0) return std::nullopt;
            return v;
        } catch (...) {
            return std::nullopt;
        }
    }

    std::optional<Request> parse_line(std::string_view raw) {
        raw = trim(raw);
        if (raw.empty()) {
            return std::nullopt;
        }

        auto tokens = split_ws(raw);
        if (tokens.empty()) {
            return std::nullopt;
        }

        std::string cmd_upper;
        cmd_upper.reserve(tokens[0].size());
        for (char ch: tokens[0]) {
            cmd_upper.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(ch))));
        }

        Request req;
        req.cmd = cmd_upper;

        if (req.cmd == "GET") {
            if (tokens.size() != 2) {
                return std::nullopt;
            }

            req.key.assign(tokens[1].begin(), tokens[1].end());
            return req;
        } else if (req.cmd == "DEL") {
            if (tokens.size() != 2) {
                return std::nullopt;
            }

            req.key.assign(tokens[1].begin(), tokens[1].end());
            return req;
        } else if (req.cmd == "SET") {
            if (tokens.size() < 3) {
                return std::nullopt;
            }

            req.key.assign(tokens[1].begin(), tokens[1].end());

            bool has_ttl = false;
            size_t value_start_idx = 2;
            size_t value_end_idx = tokens.size();

            if (tokens.size() >= 5) {
                std::string_view maybe_ex = tokens[tokens.size() - 2];
                std::string_view maybe_ttl = tokens[tokens.size() - 1];

                if (iequals(maybe_ex, "EX")) {
                    auto ttl_opt = parse_int(maybe_ttl);
                    if (!ttl_opt.has_value()) {
                        return std::nullopt; // bad TTL
                    }

                    req.ttl_sec = *ttl_opt;
                    has_ttl = true;
                    value_end_idx = tokens.size() - 2;
                }
            }

            if (value_end_idx <= value_start_idx) {
                return std::nullopt;
            }

            std::string value;

            for (size_t i = value_start_idx; i < value_end_idx; ++i) {
                if (i > value_start_idx) {
                    value.push_back(' ');
                }

                value.append(tokens[i].begin(), tokens[i].end());
            }
            req.value = std::move(value);
            return req;
        }
        return std::nullopt;
    }


}