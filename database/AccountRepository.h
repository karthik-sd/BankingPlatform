#ifndef ACCOUNT_REPOSITORY_H
#define ACCOUNT_REPOSITORY_H

#include <memory>
#include "../banking_core/models/Account.h"

class IAccountRepository {
public:
    virtual ~IAccountRepository() = default;
    virtual void save(const Account& acc) = 0;
    virtual std::unique_ptr<Account> findById(int accNo) = 0;
    virtual void beginTransaction() = 0;
    virtual void commit() = 0;
    virtual void rollback() = 0;
};

class SQLiteAccountRepository : public IAccountRepository {
public:
    void save(const Account& acc) override;
    std::unique_ptr<Account> findById(int accNo) override;
    void beginTransaction() override;
    void commit() override;
    void rollback() override;
};

#endif