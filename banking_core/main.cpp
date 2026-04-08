#include <iostream>
#include <limits>
#include "services/AuthService.h"
#include "services/BankService.h"

using namespace std;

// Helper to prevent infinite loops on bad input
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    AuthService auth;
    BankService bank;

    while (true) {
        cout << "\n1. Register\n2. Login\n3. Exit\nChoice: ";
        int choice;
        if (!(cin >> choice)) {
            clearInput();
            continue;
        }

        if (choice == 1) {
            string name, email, pass;
            cout << "Name: "; cin >> name;
            cout << "Email: "; cin >> email;
            cout << "Password: "; cin >> pass;
            
            if (auth.registerUser(name, email, pass)) {
                cout << "Registration Successful!\n";
            } else {
                cout << "Error: Email already registered.\n";
            }
        } 
        else if (choice == 2) {
            string email, pass;
            cout << "Email: "; cin >> email;
            cout << "Password: "; cin >> pass;

            User* user = auth.login(email, pass);
            if (user != nullptr) {
                cout << "Login Successful! Welcome " << user->getName() << "\n";
                
                if (user->getRole() == "CUSTOMER") {
                    int ch;
                    do {
                        cout << "\n1.Create Account\n2.Deposit\n3.Withdraw\n4.Transfer\n5.View Accounts\n6.Logout\nChoice: ";
                        if (!(cin >> ch)) { clearInput(); continue; }

                        if (ch == 1) {
                            int accNo = bank.createAccount(user->getId());
                            cout << "Account Created! Acc No: " << accNo << "\n";
                        }
                        else if (ch == 2) {
                            int acc; double amt;
                            cout << "Acc No: "; cin >> acc;
                            cout << "Amount: "; cin >> amt;
                            if (bank.deposit(acc, amt)) cout << "Deposit Successful!\n";
                            else cout << "Deposit Failed.\n";
                        }
                        else if (ch == 3) {
                            int acc; double amt;
                            cout << "Acc No: "; cin >> acc;
                            cout << "Amount: "; cin >> amt;
                            if (bank.withdraw(acc, amt)) cout << "Withdraw Successful!\n";
                            else cout << "Withdraw Failed.\n";
                        }
                        else if (ch == 4) {
                            int from, to; double amt;
                            cout << "From Acc: "; cin >> from;
                            cout << "To Acc: "; cin >> to;
                            cout << "Amount: "; cin >> amt;
                            if (bank.transfer(from, to, amt)) cout << "Transfer Successful!\n";
                            else cout << "Transfer Failed.\n";
                        }
                        else if (ch == 5) {
                            auto accs = bank.viewAccounts(user->getId());
                            for (auto a : accs) {
                                cout << "Acc: " << a->getAccountNumber() << " | Bal: " << a->getBalance() << "\n";
                            }
                        }
                    } while (ch != 6);
                }
            } else {
                cout << "Invalid Credentials or Account Blocked.\n";
            }
        } 
        else if (choice == 3) {
            break;
        }
    }
    return 0;
}