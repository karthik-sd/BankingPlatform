#include "BankServer.h"
#include <iostream>
#include <sstream>
#include <memory>

namespace asio = boost::asio;
using tcp = asio::ip::tcp;

class Session : public std::enable_shared_from_this<Session> {
public:
    Session(tcp::socket socket, BankService& service) 
        : socket_(std::move(socket)), service_(service) {}

    void start() { do_read(); }

private:
    void do_read() {
        auto self(shared_from_this());
        socket_.async_read_some(asio::buffer(data_, max_length),
            [this, self](boost::system::error_code ec, std::size_t length) {
                if (!ec) {
                    std::string request(data_, length);
                    std::string response = process_request(request);
                    do_write(response);
                }
            });
    }

    std::string process_request(const std::string& req) {
        std::stringstream ss(req);
        std::string cmd;
        ss >> cmd;

        if (cmd == "BAL") {
            int acc; ss >> acc;
            auto bal = service_.getAccountBalance(acc);

            if (bal.has_value())
                return "BALANCE:" + std::to_string(bal.value()) + "\n";
            else
                return "ERROR: Account Not Found\n";
        } 
        else if (cmd == "TXFR") {
            int f, t; double a;
            ss >> f >> t >> a;
            bool success = service_.transfer(f, t, a);
            return success ? "SUCCESS\n" : "FAILED\n";
        }

        return "ERROR\n";
    }

    void do_write(const std::string& msg) {
        auto self(shared_from_this());
        asio::async_write(socket_, asio::buffer(msg),
            [this, self](boost::system::error_code ec, std::size_t) {
                if (!ec) do_read();
            });
    }

    tcp::socket socket_;
    BankService& service_;
    char data_[1024];
    enum { max_length = 1024 };
};

BankServer::BankServer(asio::io_context& io_context, short port, BankService& service)
    : acceptor_(io_context, tcp::endpoint(tcp::v4(), port)), service_(service) {
    do_accept();
}

void BankServer::do_accept() {
    acceptor_.async_accept(
        [this](boost::system::error_code ec, tcp::socket socket) {
            if (!ec)
                std::make_shared<Session>(std::move(socket), service_)->start();

            do_accept();
        });
}