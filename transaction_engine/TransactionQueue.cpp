#include "TransactionQueue.h"
#include <stdexcept>

void TransactionQueue::push(int from, int to, double amount) {
    q.push({from, to, amount});
}

bool TransactionQueue::empty() {
    return q.empty();
}

Txn TransactionQueue::pop() {
    if (q.empty()) throw std::runtime_error("Queue empty");

    Txn t = q.front();
    q.pop();
    return t;
}