#ifndef TRANSACTION_PROCESSOR_H
#define TRANSACTION_PROCESSOR_H

#include "../banking_core/services/BankService.h"
#include "../banking_core/models/Account.h"

class TransactionProcessor {
public:
    bool processTransfer(BankService& bank, int from, int to, double amount);
    bool validateTransaction(int from, int to, double amount);
};

#endif