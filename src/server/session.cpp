#include "zenith/server/session.h"

#include <chrono>
#include <memory>

#include <asio.hpp>
#include "zenith/server/protocol.h"

namespace zenith {
    Session::Session(asio::ip::tcp::socket socket, KvStore& store)
    :socket_(std::move(socket)),
    store_(store) {}

    void Session::start() {
        do_read();
    }

    void Session::do_read() {
        auto self = shared_from_this();

        socket_.async_read_some(
                asio::buffer(buf_),
                [this, self] (std::error_code ec, std::size_t bytes_transferred) {
                    if (ec) {
                        // connection closed or some error
                        return;
                    }

                    readbuf_.append(buf_.data(), bytes_transferred);

                    auto newline_pos = readbuf_.find('\n');
                    if (newline_pos == std::string::npos) {
                        do_read();
                        return;
                    }

                    std::string line = readbuf_.substr(0, newline_pos);
                    readbuf_.erase(0, newline_pos + 1); // remove line + '\n'

                    auto req_opt = parse_line(line);
                    std::string response;

                    if (!req_opt.has_value()) {
                        // Malformed command
                        response = "-ERR\r\n";
                    } else {
                        const Request& req = *req_opt;
                        if (req.cmd == "SET") {
                            if (!req.value.has_value()) {
                                response = "-ERR\r\n";
                            } else {
                                SetOptions opt;
                                if (req.ttl_sec.has_value()) {
                                    opt.ttl == std::chrono::seconds(*req.ttl_sec);
                                } else {
                                    opt.ttl = std::nullopt;
                                }

                                bool ok = store_.set(req.key, *req.value, opt);
                                response = ok ? "+OK\r\n" : "-ERR\r\n";
                            }
                        } else if (req.cmd == "GET") {
                            auto val = store_.get(req.key);
                            if (!val.has_value()) {
                                response = "$-1\r\n";
                            } else {
                                const std::string& s = *val;
                                response.reserve(16 + s.size());
                                response.append("$");
                                response.append(std::to_string(s.size()));
                                response.append("\r\n");
                                response.append(s);
                                response.append("\r\n");
                            }
                        } else if (req.cmd == "DEL") {
                            bool removed = store_.del(req.key);
                            response = removed ? ":1\r\n" : ":0\r\n";
                        } else {
                            response = "-ERR\r\n";
                        }
                    }


                    do_write(response);


                });
    }

    void Session::do_write(const std::string& out) {
        auto self = shared_from_this();
        auto resp = std::make_shared<std::string>(out);

        asio::async_write(
                socket_,
                asio::buffer(*resp),
                [this, self, resp](std::error_code ec, std::size_t /*bytes_transferred*/) {
                    if (ec) {
                        return ;
                    }
                    do_read();
                }
                );
    }
}