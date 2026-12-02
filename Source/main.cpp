//main.cpp
#include <iostream>
#include <string>
#include "Menu.h"
#include "Login.h"
#include "PlayerRecords.h"
#include "Club.h"
#include "League.h"
#include "Tournament.h"

using namespace std;

int main()
{
    loadAccounts();   // read accounts.txt
    loadPlayers();    // Gary: read players.txt
    loadClubs();        // Brendan: read clubs.txt
    loadLeagues();      // Brendan: read leagues.txt
    loadTournaments();  // Brendan: read tournaments.txt

    cout << "===== DART CHECKER LOGIN =====" << endl;

    string role = login();

    if (role == "admin")
        mainMenu(true);
    else if (role == "user")
        mainMenu(false);

    return 0;
}