#include "Transaction.h"

Transaction::Transaction(int accNo, string type, double amount)
    : accountNumber(accNo), type(type), amount(amount) {}

int Transaction::getAccountNumber() const { return accountNumber; }
string Transaction::getType() const { return type; }
double Transaction::getAmount() const { return amount; }