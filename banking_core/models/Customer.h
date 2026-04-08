#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "User.h"

class Customer : public User {
public:
    Customer(int id, string name, string email, string password);
    string getRole() const override;
};

#endif