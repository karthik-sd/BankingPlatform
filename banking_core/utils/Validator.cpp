#include "Validator.h"

bool Validator::validateEmail(const string& email) {
    return email.find('@') != string::npos &&
           email.find('.') != string::npos;
}

bool Validator::validatePassword(const string& password) {
    return password.length() >= 6;
}

bool Validator::validateAmount(double amount) {
    return amount > 0;
}