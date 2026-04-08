#ifndef TRANSACTION_QUEUE_H
#define TRANSACTION_QUEUE_H

#include <queue>

struct Txn {
    int from;
    int to;
    double amount;
};

class TransactionQueue {
private:
    std::queue<Txn> q;

public:
    void push(int from, int to, double amount);
    bool empty();
    Txn pop();
};

#endif