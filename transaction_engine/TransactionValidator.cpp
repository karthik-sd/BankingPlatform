#include "TransactionValidator.h"

bool TransactionValidator::validateAmount(double amount) {
    return amount > 0 && amount < 1000000;
}

bool TransactionValidator::validateAccounts(int from, int to) {
    return from > 0 && to > 0 && from != to;
}