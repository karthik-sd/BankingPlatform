#ifndef CONCURRENCY_MANAGER_H
#define CONCURRENCY_MANAGER_H

#include <shared_mutex>
#include <map>
#include <mutex>
#include <algorithm>
#include <memory>

/**
 * @brief TransactionCoordinator handles fine-grained locking for accounts.
 * It ensures that transfers between two accounts are atomic and deadlock-free.
 */
class TransactionCoordinator {
private:
    std::map<int, std::unique_ptr<std::shared_mutex>> account_locks;
    std::mutex registry_mutex;

    std::shared_mutex& get_lock(int accNo) {
        std::lock_guard<std::mutex> lock(registry_mutex);
        if (account_locks.find(accNo) == account_locks.end()) {
            account_locks[accNo] = std::make_unique<std::shared_mutex>();
        }
        return *account_locks[accNo];
    }

public:
    // Exclusive lock for writing (deposit/withdraw)
    void lock_account(int accNo) {
        get_lock(accNo).lock();
    }

    void unlock_account(int accNo) {
        get_lock(accNo).unlock();
    }

    // Shared lock for reading (view balance)
    void lock_shared(int accNo) {
        get_lock(accNo).lock_shared();
    }

    void unlock_shared(int accNo) {
        get_lock(accNo).unlock_shared();
    }

    /**
     * @brief Locks two accounts in a consistent order to prevent deadlocks.
     * Uses the smaller account number first (Lock Ordering).
     */
    void lock_pair(int acc1, int acc2) {
        if (acc1 == acc2) return;
        int first = std::min(acc1, acc2);
        int second = std::max(acc1, acc2);
        
        get_lock(first).lock();
        get_lock(second).lock();
    }

    void unlock_pair(int acc1, int acc2) {
        if (acc1 == acc2) return;
        get_lock(acc1).unlock();
        get_lock(acc2).unlock();
    }
};

#endif