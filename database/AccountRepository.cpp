#include "AccountRepository.h"
#include <iostream>
#include <memory>

void SQLiteAccountRepository::save(const Account& acc) {
    // SQL: INSERT OR REPLACE INTO accounts (id, owner_id, balance, frozen) VALUES (?, ?, ?, ?);
    std::cout << "[DB] Persisting Account " << acc.getAccountNumber() << std::endl;
}

std::unique_ptr<Account> SQLiteAccountRepository::findById(int accNo) {
    // SQL: SELECT * FROM accounts WHERE id = ?;
    return std::make_unique<Account>(accNo, 101, 5000.0);
}

void SQLiteAccountRepository::beginTransaction() { /* sqlite3_exec(db, "BEGIN TRANSACTION", ...) */ }
void SQLiteAccountRepository::commit() { /* sqlite3_exec(db, "COMMIT", ...) */ }
void SQLiteAccountRepository::rollback() { /* sqlite3_exec(db, "ROLLBACK", ...) */ }