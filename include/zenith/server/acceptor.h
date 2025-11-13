#pragma once
#include <asio.hpp>
#include <thread>
#include <vector>
#include "zenith/core/sharded_store.h"
#include "zenith/config/config.h"


namespace zenith {
    class Server {
      public:
        explicit Server(const Config& cfg);
        void run();
        void stop();
       private:
         void do_accept();
         Config cfg_;
         ShardedStore store_;
//         std::vector<std::unique_ptr<asio::io_context>> io_;
//         std::vector<std::jthread> workers_;
//         std::unique_ptr<asio::ip::tcp::acceptor> acceptor_;
//         std::unique_ptr<asio::io_context> accept_io_;

        asio::io_context io_;
        asio::ip::tcp::acceptor acceptor_;

        std::vector<std::jthread> workers_;
      };

}
