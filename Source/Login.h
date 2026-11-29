//Login.h
#ifndef LOGIN_H
#define LOGIN_H

#include <string>

// One account from accounts.txt
class Account
{
public:
    std::string username;
    std::string password;
    std::string role;      // "admin" or "user"
};

void loadAccounts();       // read accounts.txt into the accounts array
std::string login();       // returns "admin", "user", or "" if the login failed
void accountMenu();        // admin only: view, add or remove accounts

#endif