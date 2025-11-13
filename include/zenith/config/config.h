#pragma once

#include <string>

namespace zenith {
    struct Config {
        uint16_t port = 7070;
        int workers = 0;
        int shards = 64;
        size_t max_memory_mb = 256;
        int fsync_interval_ms = 1000;

        std::string eviction = "slru";
        std::string admission = "tiny_lfu";

        uint16_t metrics_port = 9090;

    };

    Config load_config(const std::string& path);
}