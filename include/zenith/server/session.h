#pragma once
#include <array>
#include <string>
#include <asio.hpp>

#include "zenith/core/kv_store.h"

namespace zenith {
    class Session : public std::enable_shared_from_this<Session> {
          public:
            Session(asio::ip::tcp::socket socket, KvStore& store);
            void start();

           private:
             void do_read();
             void do_write(const std::string& out);
             asio::ip::tcp::socket socket_;
             KvStore& store_;

             std::array<char, 4096> buf_{};
             std::string readbuf_;

      };

}
