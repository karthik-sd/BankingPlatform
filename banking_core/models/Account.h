#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <mutex>

class Account {
private:
    int accountNumber;
    int ownerId;
    double balance;
    bool frozen;
    mutable std::mutex mtx; // allows locking in const methods

public:
    Account(int accNo, int ownerId, double balance);

    int getAccountNumber() const;
    int getOwnerId() const;
    
    double getBalance() const;
    bool isFrozen() const;

    void freeze();
    void unfreeze();

    void deposit(double amount);
    bool withdraw(double amount);
    bool safeTransferTo(Account& toAccount, double amount);
};

#endif