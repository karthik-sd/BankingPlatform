#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <vector>
#include <memory>
#include "../models/Account.h"
#include "../models/Transaction.h"

using namespace std;

class FileManager {
public:
    // Safely handles unique pointers for the updated BankService
    static void saveAccounts(const vector<unique_ptr<Account>>& accounts);
    static void loadAccounts(vector<unique_ptr<Account>>& accounts);

    static void saveTransactions(const vector<Transaction>& transactions);
    static void loadTransactions(vector<Transaction>& transactions);
};

#endif