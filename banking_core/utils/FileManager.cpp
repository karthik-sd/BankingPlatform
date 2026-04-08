#include "FileManager.h"
#include <fstream>
#include <filesystem>

using namespace std;

void FileManager::saveAccounts(const vector<unique_ptr<Account>>& accounts) {
    std::filesystem::create_directories("banking_core/data");
    ofstream file("banking_core/data/accounts.txt");

    for (const auto& acc : accounts) {
        file << acc->getAccountNumber() << ","
             << acc->getOwnerId() << ","
             << acc->getBalance() << "\n";
    }
    file.close();
}

void FileManager::loadAccounts(vector<unique_ptr<Account>>& accounts) {
    accounts.clear(); // Safe clear of unique_ptrs
    ifstream file("banking_core/data/accounts.txt");
    if (!file.is_open()) return;

    int accNo, ownerId;
    double balance;
    char comma;

    while (file >> accNo >> comma >> ownerId >> comma >> balance) {
        accounts.push_back(make_unique<Account>(accNo, ownerId, balance));
    }
    file.close();
}

// Transactions load/save remain exactly the same...
void FileManager::saveTransactions(const vector<Transaction>& transactions) {
    std::filesystem::create_directories("banking_core/data");
    ofstream file("banking_core/data/transactions.txt");
    for (const auto& t : transactions) {
        file << t.getAccountNumber() << "," << t.getType() << "," << t.getAmount() << "\n";
    }
    file.close();
}

void FileManager::loadTransactions(vector<Transaction>& transactions) {
    transactions.clear(); 
    ifstream file("banking_core/data/transactions.txt");
    if (!file.is_open()) return;
    int accNo; string type; double amount; char comma;
    while (file >> accNo >> comma >> type >> comma >> amount) {
        transactions.push_back(Transaction(accNo, type, amount));
    }
    file.close();
}