#ifndef LOAN_H
#define LOAN_H

class Loan {
private:
    int userId;
    double amount;

public:
    Loan(int userId, double amount);
    double getAmount();
};

#endif