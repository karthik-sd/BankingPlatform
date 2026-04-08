#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
using namespace std;

class Transaction {
private:
    int accountNumber;
    string type;
    double amount;

public:
    Transaction(int accNo, string type, double amount);

    int getAccountNumber() const;
    string getType() const;
    double getAmount() const;
};

#endif