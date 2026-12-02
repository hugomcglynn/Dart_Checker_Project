//Club.cpp
// Brendan - Tournaments, clubs and leagues
// clubs.txt stores one club per line:   name memberCount member1 member2 ...
// e.g.   City 2 Hugo Gary

#include <iostream>
#include <fstream>
#include <string>
#include "Club.h"
#include "PlayerRecords.h"

using namespace std;

const int MAX_CLUBS = 10;

Club clubs[MAX_CLUBS];   // every club
int clubCount = 0;       // how many slots of the array are in use

// Write every club to clubs.txt (replaces the old file)
void saveClubs()
{
    ofstream file("clubs.txt");

    for (int i = 0; i < clubCount; i++)
    {
        file << clubs[i].name << " " << clubs[i].memberCount;

        for (int j = 0; j < clubs[i].memberCount; j++)
        {
            file << " " << clubs[i].members[j];
        }
        file << endl;
    }
}

// Read clubs.txt into the array
void loadClubs()
{
    ifstream file("clubs.txt");   // if there's no file yet, the loop just doesn't run
    string clubName, member;
    int count;

    clubCount = 0;

    while (clubCount < MAX_CLUBS && file >> clubName >> count)
    {
        clubs[clubCount].name = clubName;
        clubs[clubCount].memberCount = 0;

        // Read that many member names
        for (int j = 0; j < count; j++)
        {
            file >> member;

            if (clubs[clubCount].memberCount < MAX_MEMBERS)
            {
                clubs[clubCount].members[clubs[clubCount].memberCount] = member;
                clubs[clubCount].memberCount++;
            }
        }

        clubCount++;
    }
}

void Club::display()
{
    cout << name << " - Members:";

    if (memberCount == 0)
        cout << " none";

    for (int i = 0; i < memberCount; i++)
    {
        cout << " " << members[i];
    }
    cout << endl;
}

// Return the position of a club in the array, or -1 if it isn't there
int findClub(string clubName)
{
    for (int i = 0; i < clubCount; i++)
    {
        if (clubs[i].name == clubName)
            return i;
    }
    return -1;
}

// Which club is this player in? Gives back "None" if they aren't in one.
string findClubOf(string playerName)
{
    for (int i = 0; i < clubCount; i++)
    {
        for (int j = 0; j < clubs[i].memberCount; j++)
        {
            if (clubs[i].members[j] == playerName)
                return clubs[i].name;
        }
    }
    return "None";
}

void createClub()
{
    if (clubCount == MAX_CLUBS)
    {
        cout << "Club list is full." << endl;
        return;
    }

    string clubName;
    cout << "Club name (one word): ";
    cin >> clubName;

    if (findClub(clubName) != -1)
    {
        cout << "That club already exists." << endl;
        return;
    }

    clubs[clubCount].name = clubName;
    clubs[clubCount].memberCount = 0;
    clubCount++;
    saveClubs();

    cout << clubName << " created." << endl;
}

void addToClub()
{
    string clubName, playerName;

    cout << "Club name: ";
    cin >> clubName;

    int c = findClub(clubName);
    if (c == -1)
    {
        cout << "No club called " << clubName << endl;
        return;
    }

    cout << "Player name: ";
    cin >> playerName;

    if (!playerExists(playerName))   // Gary's function
    {
        cout << playerName << " isn't a player. Add them in Player Profiles first." << endl;
        return;
    }

    if (findClubOf(playerName) != "None")
    {
        cout << playerName << " is already in a club." << endl;
        return;
    }

    if (clubs[c].memberCount == MAX_MEMBERS)
    {
        cout << clubName << " is full." << endl;
        return;
    }

    clubs[c].members[clubs[c].memberCount] = playerName;
    clubs[c].memberCount++;
    saveClubs();

    cout << playerName << " joined " << clubName << "." << endl;
}

void clubMenu(bool isAdmin)
{
    int choice = 0;

    while (choice != 4)   // stay in this menu until Back
    {
        cout << "\n----- CLUBS -----" << endl;
        cout << "1. View clubs" << endl;
        cout << "2. Create club (admin)" << endl;
        cout << "3. Add player to club (admin)" << endl;
        cout << "4. Back" << endl;
        cout << "Enter choice: ";

        if (!(cin >> choice))   // typed letters instead of a number
        {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        if (choice == 1)
        {
            if (clubCount == 0)
                cout << "No clubs yet." << endl;

            for (int i = 0; i < clubCount; i++)
            {
                clubs[i].display();
            }
        }
        else if ((choice == 2 || choice == 3) && !isAdmin)
        {
            cout << "Only admins can do that." << endl;
        }
        else if (choice == 2)
        {
            createClub();
        }
        else if (choice == 3)
        {
            addToClub();
        }
        else if (choice != 4)
        {
            cout << "Invalid selection!" << endl;
        }
    }
}
