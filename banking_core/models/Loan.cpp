#include "Loan.h"

Loan::Loan(int userId, double amount) : userId(userId), amount(amount) {}

double Loan::getAmount() {
    return amount;
}