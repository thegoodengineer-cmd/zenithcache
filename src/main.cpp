#include "../zenith/config/config.h"
#include "zenith/server/acceptor.h"
#include <spdlog/spdlog.h>

int main (int argc, char **argv) {
    std::string cfg_path = (argc > 1) ? argv[1] : "resources/zenithcache.yaml";
    zenith::Config cfg = zenith::load_config(cfg_path);

    spdlog::info("zenithcache starting on port {} with {} shards", cfg.port, cfg.shards);

    zenith::Server s(cfg);
    s.run();

    // TODO: create server, start acceptor, run io threads, start metrics http

    return 0;
}

