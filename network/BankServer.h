#ifndef BANK_SERVER_H
#define BANK_SERVER_H

#include <boost/asio.hpp>
#include "../banking_core/services/BankService.h"

class BankServer {
public:
    BankServer(boost::asio::io_context& io_context, short port, BankService& service);

private:
    void do_accept();
    boost::asio::ip::tcp::acceptor acceptor_;
    BankService& service_;
};

#endif