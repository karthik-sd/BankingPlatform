#ifndef AUTHSERVICE_H
#define AUTHSERVICE_H

#include <vector>
#include <string>
#include "../models/User.h"
#include "../models/Customer.h"
#include "../models/Admin.h"

using namespace std;

class AuthService {
private:
    vector<User*> users;
    int idCounter;

public:
    AuthService();
    ~AuthService();

    bool registerUser(const string& name, const string& email, const string& password);
    User* login(const string& email, const string& password);
    vector<User*>& getUsers();
};

#endif