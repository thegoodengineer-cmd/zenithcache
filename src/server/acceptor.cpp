#include "zenith/server/acceptor.h"
#include "zenith/config/config.h"
#include "zenith/server/session.h"

#include <asio.hpp>
#include <spdlog/spdlog.h>

#include <stdexcept>

namespace zenith {
    using asio::ip::tcp;

    Server::Server(const Config& cfg)
    : cfg_(cfg),
      store_(static_cast<std::size_t>(cfg.shards),
             static_cast<std::size_t>(cfg.max_memory_mb) * 1024 * 1024),
             io_(),
      acceptor_(io_) {
        std::size_t workers = 0;

        if (cfg_.workers > 0) {
            workers = static_cast<std::size_t>(cfg_.workers);
        } else {
            auto hc = std::thread::hardware_concurrency();
            workers = hc > 0? static_cast<std::size_t>(hc) : 1;
        }

        workers_.reserve(workers > 0 ? workers - 1 : 0);

        tcp::endpoint endpoint(tcp::v4(), cfg_.port);

        std::error_code ec;
        acceptor_.open(endpoint.protocol(), ec);
        if (ec) {
            throw std::runtime_error("Failed to open acceptor: " + ec.message());
        }

        acceptor_.set_option(asio::socket_base::reuse_address(true), ec);
        if (ec) {
            throw std::runtime_error("Failed to set reuse_address: " + ec.message());
        }

        acceptor_.bind(endpoint, ec);

        if (ec) {
            throw std::runtime_error("Failed to listen: " + ec.message());
        }

        std::size_t threads_to_spawn = workers > 0 ? workers - 1 : 0;

        for (std::size_t i = 0; i < threads_to_spawn; ++i) {
            workers_.emplace_back([this]() {
                asio::executor_work_guard<asio::io_context::executor_type> guard(io_.get_executor());
                io_.run();
            });
        }


    }

    void Server::run() {
        do_accept();

        asio::executor_work_guard<asio::io_context::executor_type> guard(io_.get_executor());
        io_.run();
    }

    void Server::stop() {
        std::error_code ec;
        acceptor_.cancel(ec);
        acceptor_.close(ec);

        io_.stop();

        // std::jthread will auto join upon destroy
    }

    void Server::do_accept() {
        acceptor_.async_accept(
                [this](std::error_code ec, tcp::socket socket) {
                    if (!ec) {
                        auto session = std::make_shared<Session>(std::move(socket), store_);
                        session->start();
                    } else {
                        if (ec == asio::error::operation_aborted) {
                            return;
                        }
                        spdlog::warn("Accept error: {}", ec.message());
                    }
                    do_accept();
                }
                );
    }

}