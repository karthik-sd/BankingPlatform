#include "User.h"

User::User(int id, string name, string email, string password)
    : id(id), name(name), email(email), password(password), blocked(false) {}

User::~User() {}

int User::getId() const { return id; }
string User::getName() const { return name; }
string User::getEmail() const { return email; }
bool User::isBlocked() const { return blocked; }

void User::block() { blocked = true; }
void User::unblock() { blocked = false; }

bool User::validatePassword(string pass) const {
    return pass == password;
}