//PlayerRecords.cpp
// Gary - Players and records
// players.txt stores one player per line:   id name wins losses
// history.txt stores one finished game per line.

#include <iostream>
#include <fstream>
#include <string>
#include "Player.h"
#include "PlayerRecords.h"
#include "Club.h"

using namespace std;

const int MAX_PROFILES = 50;

Player players[MAX_PROFILES];   // every player
int playerCount = 0;            // how many slots of the array are in use

// Write every player to players.txt (replaces the old file)
void savePlayers()
{
    ofstream file("players.txt");

    for (int i = 0; i < playerCount; i++)
    {
        file << players[i].id << " " << players[i].name << " "
             << players[i].wins << " " << players[i].losses << endl;
    }
}

// Read players.txt into the array
void loadPlayers()
{
    ifstream file("players.txt");   // if there's no file yet, the loop just doesn't run
    int id, wins, losses;
    string name;

    playerCount = 0;

    while (file >> id >> name >> wins >> losses)
    {
        if (playerCount < MAX_PROFILES)
        {
            players[playerCount].id = id;
            players[playerCount].name = name;
            players[playerCount].wins = wins;
            players[playerCount].losses = losses;
            playerCount++;
        }
    }
}

// Return the position of a player in the array, or -1 if they aren't there
int findPlayer(string name)
{
    for (int i = 0; i < playerCount; i++)
    {
        if (players[i].name == name)
            return i;
    }
    return -1;
}

bool playerExists(string name)
{
    return findPlayer(name) != -1;
}

// Add a new player with the next free ID. Returns false if the array is full.
bool addPlayer(string name)
{
    if (playerCount == MAX_PROFILES)
        return false;

    // New ID = highest ID so far + 1
    int newId = 1;
    for (int i = 0; i < playerCount; i++)
    {
        if (players[i].id >= newId)
            newId = players[i].id + 1;
    }

    players[playerCount].id = newId;
    players[playerCount].name = name;
    players[playerCount].wins = 0;
    players[playerCount].losses = 0;
    playerCount++;

    savePlayers();
    return true;
}

// Called by game.cpp at the end of a game
void recordGame(string names[], int numPlayers, string winner, int startingScore)
{
    for (int i = 0; i < numPlayers; i++)
    {
        // Someone new gets a profile made for them
        if (!playerExists(names[i]))
            addPlayer(names[i]);

        int index = findPlayer(names[i]);

        if (index != -1)
        {
            if (names[i] == winner)
                players[index].wins++;
            else
                players[index].losses++;
        }
    }

    savePlayers();

    // ios::app adds to the end of the file instead of replacing it
    ofstream history("history.txt", ios::app);

    history << startingScore << " | Winner: " << winner << " | Players:";
    for (int i = 0; i < numPlayers; i++)
    {
        history << " " << names[i];
    }
    history << endl;

    cout << "Result saved to the player records." << endl;
}

void showHistory()
{
    ifstream file("history.txt");
    string line;
    int gameNumber = 0;

    cout << "\n===== GAME HISTORY =====" << endl;

    while (getline(file, line))   // read the file one line at a time
    {
        gameNumber++;
        cout << "Game " << gameNumber << ": " << line << endl;
    }

    if (gameNumber == 0)
        cout << "No games played yet." << endl;
}

void showLeaderboard()
{
    // Copy the players so sorting doesn't change the saved order
    Player sorted[MAX_PROFILES];
    for (int i = 0; i < playerCount; i++)
    {
        sorted[i] = players[i];
    }

    // Bubble sort: most wins first
    for (int i = 0; i < playerCount - 1; i++)
    {
        for (int j = 0; j < playerCount - 1 - i; j++)
        {
            if (sorted[j].wins < sorted[j + 1].wins)
            {
                Player temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    cout << "\n===== LEADERBOARD =====" << endl;

    if (playerCount == 0)
        cout << "No players yet." << endl;

    for (int i = 0; i < playerCount; i++)
    {
        cout << i + 1 << ". " << sorted[i].name
             << " - Wins: " << sorted[i].wins
             << ", Losses: " << sorted[i].losses
             << " | Club: " << findClubOf(sorted[i].name) << endl;
    }
}

// Ask for a name and add that player
void addPlayerMenu()
{
    string name;
    cout << "Player name (one word): ";
    cin >> name;

    if (playerExists(name))
        cout << name << " already exists." << endl;
    else if (addPlayer(name))
        cout << name << " added." << endl;
    else
        cout << "Player list is full." << endl;
}

// Remove a player by ID
void removePlayerMenu()
{
    int id;
    cout << "ID of the player to remove: ";
    cin >> id;

    for (int i = 0; i < playerCount; i++)
    {
        if (players[i].id == id)
        {
            cout << players[i].name << " removed." << endl;

            // Move every player after this one a place to the left
            for (int j = i; j < playerCount - 1; j++)
            {
                players[j] = players[j + 1];
            }

            playerCount--;
            savePlayers();
            return;
        }
    }

    cout << "No player with that ID." << endl;
}

void playerMenu(bool isAdmin)
{
    int choice = 0;

    while (choice != 4)   // stay in this menu until Back
    {
        cout << "\n----- PLAYER PROFILES -----" << endl;
        cout << "1. View players" << endl;
        cout << "2. Add player (admin)" << endl;
        cout << "3. Remove player (admin)" << endl;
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
            if (playerCount == 0)
                cout << "No players yet." << endl;

            for (int i = 0; i < playerCount; i++)
            {
                players[i].display();
            }
        }
        else if ((choice == 2 || choice == 3) && !isAdmin)
        {
            cout << "Only admins can do that." << endl;
        }
        else if (choice == 2)
        {
            addPlayerMenu();
        }
        else if (choice == 3)
        {
            removePlayerMenu();
        }
        else if (choice != 4)
        {
            cout << "Invalid selection!" << endl;
        }
    }
}