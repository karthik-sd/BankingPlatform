#include "Customer.h"

Customer::Customer(int id, string name, string email, string password)
    : User(id, name, email, password) {}

string Customer::getRole() const {
    return "CUSTOMER";
}