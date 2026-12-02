//League.cpp
// Brendan - Tournaments, clubs and leagues
// A win is worth 2 points.
// leagues.txt stores each league as:   name rowCount
// then one line per player:            name played won

#include <iostream>
#include <fstream>
#include <string>
#include "League.h"
#include "PlayerRecords.h"

using namespace std;

const int MAX_LEAGUES = 5;

League leagues[MAX_LEAGUES];   // every league
int leagueCount = 0;           // how many slots of the array are in use

// Write every league to leagues.txt (replaces the old file)
void saveLeagues()
{
    ofstream file("leagues.txt");

    for (int i = 0; i < leagueCount; i++)
    {
        file << leagues[i].name << " " << leagues[i].rowCount << endl;

        for (int j = 0; j < leagues[i].rowCount; j++)
        {
            file << leagues[i].table[j].name << " "
                 << leagues[i].table[j].played << " "
                 << leagues[i].table[j].won << endl;
        }
    }
}

// Read leagues.txt into the array
void loadLeagues()
{
    ifstream file("leagues.txt");   // if there's no file yet, the loop just doesn't run
    string leagueName, playerName;
    int count, played, won;

    leagueCount = 0;

    while (leagueCount < MAX_LEAGUES && file >> leagueName >> count)
    {
        leagues[leagueCount].name = leagueName;
        leagues[leagueCount].rowCount = 0;

        // Read that many rows of the table
        for (int j = 0; j < count; j++)
        {
            file >> playerName >> played >> won;

            int row = leagues[leagueCount].rowCount;
            if (row < MAX_LEAGUE_PLAYERS)
            {
                leagues[leagueCount].table[row].name = playerName;
                leagues[leagueCount].table[row].played = played;
                leagues[leagueCount].table[row].won = won;
                leagues[leagueCount].rowCount++;
            }
        }

        leagueCount++;
    }
}

int League::findRow(string playerName)
{
    for (int i = 0; i < rowCount; i++)
    {
        if (table[i].name == playerName)
            return i;
    }
    return -1;
}

void League::showTable()
{
    // Bubble sort: most wins (so most points) at the top
    for (int i = 0; i < rowCount - 1; i++)
    {
        for (int j = 0; j < rowCount - 1 - i; j++)
        {
            if (table[j].won < table[j + 1].won)
            {
                LeagueRow temp = table[j];
                table[j] = table[j + 1];
                table[j + 1] = temp;
            }
        }
    }

    cout << "\n===== " << name << " =====" << endl;
    cout << "Pos\tName\tP\tW\tL\tPts" << endl;

    for (int i = 0; i < rowCount; i++)
    {
        int lost = table[i].played - table[i].won;
        int points = table[i].won * 2;

        cout << i + 1 << "\t" << table[i].name << "\t" << table[i].played << "\t"
             << table[i].won << "\t" << lost << "\t" << points << endl;
    }
}

// Return the position of a league in the array, or -1 if it isn't there
int findLeague(string leagueName)
{
    for (int i = 0; i < leagueCount; i++)
    {
        if (leagues[i].name == leagueName)
            return i;
    }
    return -1;
}

void createLeague()
{
    if (leagueCount == MAX_LEAGUES)
    {
        cout << "League list is full." << endl;
        return;
    }

    string leagueName;
    cout << "League name (one word): ";
    cin >> leagueName;

    if (findLeague(leagueName) != -1)
    {
        cout << "That league already exists." << endl;
        return;
    }

    leagues[leagueCount].name = leagueName;
    leagues[leagueCount].rowCount = 0;
    leagueCount++;
    saveLeagues();

    cout << leagueName << " created." << endl;
}

void addToLeague()
{
    string leagueName, playerName;

    cout << "League name: ";
    cin >> leagueName;

    int l = findLeague(leagueName);
    if (l == -1)
    {
        cout << "No league called " << leagueName << endl;
        return;
    }

    cout << "Player name: ";
    cin >> playerName;

    if (!playerExists(playerName))   // Gary's function
    {
        cout << playerName << " isn't a player. Add them in Player Profiles first." << endl;
        return;
    }

    if (leagues[l].findRow(playerName) != -1)
    {
        cout << playerName << " is already in this league." << endl;
        return;
    }

    if (leagues[l].rowCount == MAX_LEAGUE_PLAYERS)
    {
        cout << leagueName << " is full." << endl;
        return;
    }

    int row = leagues[l].rowCount;
    leagues[l].table[row].name = playerName;
    leagues[l].table[row].played = 0;
    leagues[l].table[row].won = 0;
    leagues[l].rowCount++;
    saveLeagues();

    cout << playerName << " added to " << leagueName << "." << endl;
}

void recordLeagueResult()
{
    string leagueName, winner, loser;

    cout << "League name: ";
    cin >> leagueName;

    int l = findLeague(leagueName);
    if (l == -1)
    {
        cout << "No league called " << leagueName << endl;
        return;
    }

    cout << "Winner: ";
    cin >> winner;
    cout << "Loser: ";
    cin >> loser;

    int w = leagues[l].findRow(winner);
    int lo = leagues[l].findRow(loser);

    if (w == -1 || lo == -1 || w == lo)
    {
        cout << "Enter two different players who are in this league." << endl;
        return;
    }

    leagues[l].table[w].played++;
    leagues[l].table[w].won++;
    leagues[l].table[lo].played++;
    saveLeagues();

    cout << "Result saved." << endl;
}

void leagueMenu(bool isAdmin)
{
    int choice = 0;

    while (choice != 5)   // stay in this menu until Back
    {
        cout << "\n----- LEAGUES -----" << endl;
        cout << "1. View league tables" << endl;
        cout << "2. Create league (admin)" << endl;
        cout << "3. Add player to league (admin)" << endl;
        cout << "4. Record a result (admin)" << endl;
        cout << "5. Back" << endl;
        cout << "Enter choice: ";

        if (!(cin >> choice))   // typed letters instead of a number
        {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        if (choice == 1)
        {
            if (leagueCount == 0)
                cout << "No leagues yet." << endl;

            for (int i = 0; i < leagueCount; i++)
            {
                leagues[i].showTable();
            }
        }
        else if (choice >= 2 && choice <= 4 && !isAdmin)
        {
            cout << "Only admins can do that." << endl;
        }
        else if (choice == 2)
        {
            createLeague();
        }
        else if (choice == 3)
        {
            addToLeague();
        }
        else if (choice == 4)
        {
            recordLeagueResult();
        }
        else if (choice != 5)
        {
            cout << "Invalid selection!" << endl;
        }
    }
}
