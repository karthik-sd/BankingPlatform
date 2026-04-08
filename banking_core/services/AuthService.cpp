#include "AuthService.h"

AuthService::AuthService() : idCounter(1) {
    users.push_back(new Admin(idCounter++, "Admin", "admin@bank.com", "admin"));
}

AuthService::~AuthService() {
    for (auto u : users) delete u;
}

bool AuthService::registerUser(const string& name, const string& email, const string& password) {
    // Added duplicate email check to satisfy QA test requirements
    for (auto u : users) {
        if (u->getEmail() == email) {
            return false; // Email already exists
        }
    }
    users.push_back(new Customer(idCounter++, name, email, password));
    return true;
}

User* AuthService::login(const string& email, const string& password) {
    for (auto u : users) {
        if (u->getEmail() == email && u->validatePassword(password)) {
            if (u->isBlocked()) {
                return nullptr; // Account Blocked
            }
            return u;
        }
    }
    return nullptr; // Invalid Credentials
}

vector<User*>& AuthService::getUsers() {
    return users;
}