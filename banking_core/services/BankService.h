#ifndef BANKSERVICE_H
#define BANKSERVICE_H

#include <vector>
#include <memory>
#include <optional>
#include <mutex>
#include <unordered_map>

#include "../models/Account.h"
#include "../models/Transaction.h"
#include "../utils/Logger.h"
#include "../../core/ConcurrencyManager.h"
#include "../../database/AccountRepository.h"
#include "../../transaction_engine/TransactionProcessor.h"
#include "../../transaction_engine/TransactionQueue.h"

using namespace std;

class BankService {
private:
    // Fixed to unique_ptr for strict ownership and leak prevention
    vector<unique_ptr<Account>> accounts; 
    vector<Transaction> transactions;
    int accountCounter = 1001;

    Logger* logger;
    unique_ptr<IAccountRepository> repository;
    
    TransactionCoordinator coordinator;
    TransactionProcessor txProcessor;

    // Thread-safe rate limiting
    unordered_map<int, int> txnCounter;
    mutex rateLimitMtx;

public:
    BankService();
    BankService(Logger& log, unique_ptr<IAccountRepository> repo);
    ~BankService();

    int createAccount(int userId);
    bool deposit(int accNo, double amount);
    bool withdraw(int accNo, double amount);
    bool transfer(int from, int to, double amount);
    bool batchTransfer(const vector<Txn>& batch);

    Account* getAccountPtr(int accNo);
    optional<double> getAccountBalance(int accNo) const;
    bool accountExists(int accNo) const;

    bool freezeAccount(int accNo);
    bool unfreezeAccount(int accNo);
    bool closeAccount(int accNo);
    bool reopenAccount(int accNo);

    double getTotalBalance(int userId);
    double calculateInterest(int accNo, double rate);
    bool applyMonthlyInterest(double rate);
    vector<Account*> getRichAccounts(double threshold);

    bool isRateLimited(int accNo);
    vector<Transaction> getTransactionsForAccount(int accNo);

    void saveData();
    void loadData();
    void persistAll();
};

#endif