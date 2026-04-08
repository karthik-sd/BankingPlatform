#include "BatchProcessor.h"

int BatchProcessor::processBatch(BankService& bank, TransactionQueue& queue) {
    int success = 0;

    while (!queue.empty()) {
        Txn t = queue.pop();
        if (bank.transfer(t.from, t.to, t.amount))
            success++;
    }

    return success;
}