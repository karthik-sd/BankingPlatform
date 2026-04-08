#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

class User {
protected:
    int id;
    string name;
    string email;
    string password;
    bool blocked;

public:
    User(int id, string name, string email, string password);
    virtual ~User();

    int getId() const;
    string getName() const;
    string getEmail() const;
    bool isBlocked() const;

    void block();
    void unblock();
    bool validatePassword(string pass) const;

    virtual string getRole() const = 0;
};

#endif