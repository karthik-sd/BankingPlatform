#ifndef TRANSACTION_VALIDATOR_H
#define TRANSACTION_VALIDATOR_H

class TransactionValidator {
public:
    bool validateAmount(double amount);
    bool validateAccounts(int from, int to);
};

#endif