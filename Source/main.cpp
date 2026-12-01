//main.cpp
#include <iostream>
#include <string>
#include "Menu.h"
#include "Login.h"
#include "PlayerRecords.h"

using namespace std;

int main()
{
    loadAccounts();   // read accounts.txt
    loadPlayers();    // Gary: read players.txt

    cout << "===== DART CHECKER LOGIN =====" << endl;

    string role = login();

    if (role == "admin")
        mainMenu(true);
    else if (role == "user")
        mainMenu(false);

    return 0;
}