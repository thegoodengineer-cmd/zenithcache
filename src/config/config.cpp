#include "../../zenith/config/config.h"
#include <yaml-cpp/yaml.h>


namespace zenith {
    Config load_config(const std::string& path) {
        YAML::Node n = YAML::LoadFile(path);
        Config c;
        if (n["port"]) c.port = n["port"].as<uint16_t>();
        if (n["workers"]) c.workers = n["workers"].as<int>();
        if (n["shards"]) c.shards = n["shards"].as<int>();
        if (n["max_memory_mb"]) c.max_memory_mb = n["max_memory_mb"].as<size_t>();
        if (n["fsync_interval_ms"]) c.fsync_interval_ms = n["fsync_interval_ms"].as<int>();
        if (n["eviction"]) c.eviction = n["eviction"].as<std::string>();
        if (n["admission"]) c.admission = n["admission"].as<std::string>();
        if (n["metrics_port"]) c.metrics_port = n["metrics_port"].as<uint16_t>();
        return c;
    }
}


