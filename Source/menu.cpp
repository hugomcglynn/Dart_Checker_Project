//Menu.cpp
#include <iostream>
#include <limits>
#include "Menu.h"
#include "Game.h"
#include "Login.h"
#include "PlayerRecords.h"
#include "Club.h"
#include "League.h"
#include "Tournament.h"

using namespace std;

static void newGameMenu()
{
    int choice = 0;

    cout << "\n1. Short game (301)" << endl;
    cout << "2. Long game (501)" << endl;
    cout << "3. Back" << endl;
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1)
        playGame(301);
    else if (choice == 2)
        playGame(501);
}

void mainMenu(bool isAdmin)
{
    int choice = 0;

    while (choice != 8)   // keep showing the menu until Exit
    {
        cout << "\n================================" << endl;
        cout << "          DART CHECKER" << endl;
        cout << "================================" << endl;
        cout << "1. New Game" << endl;
        cout << "2. Game History" << endl;
        cout << "3. Leaderboards" << endl;
        cout << "4. Player Profiles" << endl;
        cout << "5. Clubs" << endl;
        cout << "6. Leagues" << endl;
        cout << "7. Tournaments" << endl;
        cout << "8. Exit" << endl;

        if (isAdmin)
            cout << "9. Manage Accounts" << endl;   // only admins see this

        cout << "================================" << endl;
        cout << "Enter choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
        }

        switch (choice)
        {
            case 1: newGameMenu(); break;
            case 2: showHistory(); break;               // Gary
            case 3: showLeaderboard(); break;           // Gary/Brendan
            case 4: playerMenu(isAdmin); break;         // Gary
            case 5: clubMenu(isAdmin); break;          // Brendan
            case 6: leagueMenu(isAdmin); break;        // Brendan
            case 7: tournamentMenu(isAdmin); break;    // Brendan
            case 8: cout << "Exiting..." << endl; break;
            case 9:
                if (isAdmin)
                    accountMenu();
                else
                    cout << "Invalid selection!" << endl;   // users don't have option 9
                break;
            default: cout << "Invalid selection!" << endl;
        }
    }
}