#include "BankService.h"
#include "../utils/Validator.h"
#include "../utils/FileManager.h"
#include "../../transaction_engine/RetryHandler.h"
#include "../../transaction_engine/BatchProcessor.h"

#include <thread>
#include <chrono>

using namespace std;

// ================== CONSTRUCTORS ==================

BankService::BankService()
{
    logger = new Logger();   // owned internally
    repository = make_unique<SQLiteAccountRepository>();
    loadData();
}

BankService::BankService(Logger& log, unique_ptr<IAccountRepository> repo)
{
    logger = &log;   // NOT owned
    repository = repo ? std::move(repo)
                      : make_unique<SQLiteAccountRepository>();
    loadData();
}

BankService::~BankService()
{
    persistAll();
    if (logger) delete logger; // Prevent memory leak
}

// ================== CORE ==================

int BankService::createAccount(int userId)
{
    coordinator.lock_account(accountCounter);

    auto acc = make_unique<Account>(accountCounter, userId, 0.0);
    accounts.push_back(std::move(acc));

    coordinator.unlock_account(accountCounter);

    logger->log("Account created: " + to_string(accountCounter));

    return accountCounter++;
}

bool BankService::deposit(int accNo, double amount)
{
    if (!Validator::validateAmount(amount)) return false;

    Account* acc = getAccountPtr(accNo);
    if (!acc || acc->isFrozen()) return false;

    coordinator.lock_account(accNo);

    acc->deposit(amount);
    transactions.emplace_back(accNo, "DEPOSIT", amount);

    coordinator.unlock_account(accNo);

    return true;
}

bool BankService::withdraw(int accNo, double amount)
{
    if (!Validator::validateAmount(amount)) return false;

    Account* acc = getAccountPtr(accNo);
    if (!acc || acc->isFrozen()) return false;

    coordinator.lock_account(accNo);

    bool success = acc->withdraw(amount);

    if (success)
        transactions.emplace_back(accNo, "WITHDRAW", amount);

    coordinator.unlock_account(accNo);

    return success;
}

bool BankService::transfer(int from, int to, double amount)
{
    if (isRateLimited(from)) {
        logger->log("Rate limit exceeded for account " + to_string(from));
        return false;
    }

    RetryHandler retry;
    int attempts = 0;

    while (retry.shouldRetry(attempts))
    {
        coordinator.lock_pair(from, to);

        bool success = txProcessor.processTransfer(*this, from, to, amount);

        coordinator.unlock_pair(from, to);

        if (success)
        {
            transactions.emplace_back(from, "TRANSFER_OUT", amount);
            transactions.emplace_back(to, "TRANSFER_IN", amount);

            logger->log("Transfer success: " + to_string(from) + " -> " + to_string(to));
            return true;
        }

        attempts++;
        this_thread::sleep_for(chrono::milliseconds(50));
    }

    logger->log("Transfer failed");
    return false;
}

// ================== HELPERS ==================

Account* BankService::getAccountPtr(int accNo)
{
    for (auto& acc : accounts)
        if (acc->getAccountNumber() == accNo)
            return acc.get();

    return nullptr;
}

bool BankService::isRateLimited(int accNo)
{
    // FIX: Thread-safe access to the static map
    lock_guard<mutex> lock(rateLimitMtx);
    txnCounter[accNo]++;
    return txnCounter[accNo] > 5;
}

vector<Transaction> BankService::getTransactionsForAccount(int accNo)
{
    vector<Transaction> result;
    for (const auto& t : transactions)
        if (t.getAccountNumber() == accNo)
            result.push_back(t);
    return result;
}

// ================== DATA MANAGEMENT ==================

void BankService::persistAll() { saveData(); }

void BankService::loadData()
{
    FileManager::loadAccounts(accounts);
    for (const auto& acc : accounts) {
        if (acc->getAccountNumber() >= accountCounter) {
            accountCounter = acc->getAccountNumber() + 1;
        }
    }
    FileManager::loadTransactions(transactions);
}

void BankService::saveData()
{
    FileManager::saveAccounts(accounts);
    FileManager::saveTransactions(transactions);
}

// (Other minor methods remain the same but are mapped properly to the class)
optional<double> BankService::getAccountBalance(int accNo) const {
    for (const auto& acc : accounts)
        if (acc->getAccountNumber() == accNo) return acc->getBalance();
    return nullopt;
}

bool BankService::accountExists(int accNo) const { return getAccountBalance(accNo).has_value(); }

bool BankService::freezeAccount(int accNo) { 
    Account* acc = getAccountPtr(accNo);
    if (!acc) return false;
    acc->freeze(); return true;
}

bool BankService::unfreezeAccount(int accNo) { 
    Account* acc = getAccountPtr(accNo);
    if (!acc) return false;
    acc->unfreeze(); return true;
}

double BankService::calculateInterest(int accNo, double rate) {
    auto bal = getAccountBalance(accNo);
    return bal.has_value() ? bal.value() * rate / 100 : 0;
}

bool BankService::applyMonthlyInterest(double rate) {
    if (rate <= 0) return false;
    for (auto& acc : accounts) acc->deposit(acc->getBalance() * rate / 100);
    return true;
}