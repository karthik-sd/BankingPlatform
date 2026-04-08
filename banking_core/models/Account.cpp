#include "Account.h"

Account::Account(int accNo, int ownerId, double balance)
    : accountNumber(accNo),
      ownerId(ownerId),
      balance(balance),
      frozen(false) {}

int Account::getAccountNumber() const { return accountNumber; }
int Account::getOwnerId() const { return ownerId; }

double Account::getBalance() const {
    std::lock_guard<std::mutex> lock(mtx);
    return balance;
}

bool Account::isFrozen() const {
    std::lock_guard<std::mutex> lock(mtx);
    return frozen;
}

void Account::freeze() {
    std::lock_guard<std::mutex> lock(mtx);
    frozen = true;
}

void Account::unfreeze() {
    std::lock_guard<std::mutex> lock(mtx);
    frozen = false;
}

void Account::deposit(double amount) {
    std::lock_guard<std::mutex> lock(mtx);
    if (amount > 0 && !frozen)
        balance += amount;
}

bool Account::withdraw(double amount) {
    std::lock_guard<std::mutex> lock(mtx);
    if (amount > 0 && balance >= amount && !frozen) {
        balance -= amount;
        return true;
    }
    return false;
}

bool Account::safeTransferTo(Account& toAccount, double amount) {
    if (this == &toAccount) return false;

    // std::scoped_lock locks both mutexes simultaneously to prevent deadlocks
    std::scoped_lock lock(this->mtx, toAccount.mtx);

    if (amount <= 0 || balance < amount || frozen || toAccount.frozen)
        return false;

    balance -= amount;
    toAccount.balance += amount;
    return true;
}