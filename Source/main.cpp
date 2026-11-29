//main.cpp
#include <iostream>
#include <string>
#include "Menu.h"
#include "Login.h"

using namespace std;

int main()
{
    loadAccounts();   // read accounts.txt

    cout << "===== DART CHECKER LOGIN =====" << endl;

    string role = login();

    if (role == "admin")
        mainMenu(true);
    else if (role == "user")
        mainMenu(false);

    return 0;
}