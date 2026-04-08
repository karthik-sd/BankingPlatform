#ifndef BATCH_PROCESSOR_H
#define BATCH_PROCESSOR_H

#include "TransactionQueue.h"
#include "../banking_core/services/BankService.h"

class BatchProcessor {
public:
    int processBatch(BankService& bank, TransactionQueue& queue);
};

#endif