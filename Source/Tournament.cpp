//Tournament.cpp
// Brendan - Tournaments, clubs and leagues
// Every player plays every other player once. Most wins = champion.
// tournaments.txt stores each tournament as:   name entrantCount fixtureCount
// then the entrants' names, then one line per fixture:   player1 player2 winner
// A winner of "-" means the match hasn't been played yet.

#include <iostream>
#include <fstream>
#include <string>
#include "Tournament.h"
#include "PlayerRecords.h"

using namespace std;

const int MAX_TOURNAMENTS = 5;

Tournament tournaments[MAX_TOURNAMENTS];   // every tournament
int tournamentCount = 0;                   // how many slots of the array are in use

// Write every tournament to tournaments.txt (replaces the old file)
void saveTournaments()
{
    ofstream file("tournaments.txt");

    for (int i = 0; i < tournamentCount; i++)
    {
        file << tournaments[i].name << " "
             << tournaments[i].entrantCount << " "
             << tournaments[i].fixtureCount << endl;

        for (int j = 0; j < tournaments[i].entrantCount; j++)
        {
            file << tournaments[i].entrants[j] << " ";
        }
        file << endl;

        for (int j = 0; j < tournaments[i].fixtureCount; j++)
        {
            string winner = tournaments[i].fixtures[j].winner;
            if (winner == "")
                winner = "-";   // a blank can't be read back, so save "-" instead

            file << tournaments[i].fixtures[j].player1 << " "
                 << tournaments[i].fixtures[j].player2 << " "
                 << winner << endl;
        }
    }
}

// Read tournaments.txt into the array
void loadTournaments()
{
    ifstream file("tournaments.txt");   // if there's no file yet, the loop just doesn't run
    string tournamentName;
    int entrants, fixtures;

    tournamentCount = 0;

    while (tournamentCount < MAX_TOURNAMENTS && file >> tournamentName >> entrants >> fixtures)
    {
        if (entrants > MAX_ENTRANTS || fixtures > MAX_FIXTURES)
            break;   // the file has been changed by hand, so stop

        int t = tournamentCount;
        tournaments[t].name = tournamentName;
        tournaments[t].entrantCount = entrants;
        tournaments[t].fixtureCount = fixtures;

        for (int j = 0; j < entrants; j++)
        {
            file >> tournaments[t].entrants[j];
        }

        for (int j = 0; j < fixtures; j++)
        {
            file >> tournaments[t].fixtures[j].player1
                 >> tournaments[t].fixtures[j].player2
                 >> tournaments[t].fixtures[j].winner;

            if (tournaments[t].fixtures[j].winner == "-")
                tournaments[t].fixtures[j].winner = "";   // "-" means not played yet
        }

        tournamentCount++;
    }
}

void Tournament::makeFixtures()
{
    fixtureCount = 0;

    // j starts at i + 1, so nobody plays themselves and no match is made twice
    for (int i = 0; i < entrantCount; i++)
    {
        for (int j = i + 1; j < entrantCount; j++)
        {
            fixtures[fixtureCount].player1 = entrants[i];
            fixtures[fixtureCount].player2 = entrants[j];
            fixtures[fixtureCount].winner = "";
            fixtureCount++;
        }
    }
}

void Tournament::display()
{
    cout << "\n===== " << name << " =====" << endl;

    cout << "Players:";
    for (int i = 0; i < entrantCount; i++)
    {
        cout << " " << entrants[i];
    }
    cout << endl;

    if (fixtureCount == 0)
    {
        cout << "No fixtures yet." << endl;
        return;
    }

    // List every match and its result
    int matchesPlayed = 0;

    cout << "Fixtures:" << endl;
    for (int i = 0; i < fixtureCount; i++)
    {
        cout << "  " << i + 1 << ". " << fixtures[i].player1 << " vs " << fixtures[i].player2;

        if (fixtures[i].winner == "")
        {
            cout << "  (not played)" << endl;
        }
        else
        {
            cout << "  Winner: " << fixtures[i].winner << endl;
            matchesPlayed++;
        }
    }

    // Count each player's wins and find who has the most
    string leader = "";
    int mostWins = -1;

    cout << "Wins:" << endl;
    for (int i = 0; i < entrantCount; i++)
    {
        int wins = 0;
        for (int j = 0; j < fixtureCount; j++)
        {
            if (fixtures[j].winner == entrants[i])
                wins++;
        }

        cout << "  " << entrants[i] << ": " << wins << endl;

        if (wins > mostWins)
        {
            mostWins = wins;
            leader = entrants[i];
        }
    }

    if (matchesPlayed == fixtureCount)
        cout << "CHAMPION: " << leader << endl;
    else
        cout << matchesPlayed << " of " << fixtureCount << " matches played." << endl;
}

// Return the position of a tournament in the array, or -1 if it isn't there
int findTournament(string tournamentName)
{
    for (int i = 0; i < tournamentCount; i++)
    {
        if (tournaments[i].name == tournamentName)
            return i;
    }
    return -1;
}

void createTournament()
{
    if (tournamentCount == MAX_TOURNAMENTS)
    {
        cout << "Tournament list is full." << endl;
        return;
    }

    string tournamentName;
    cout << "Tournament name (one word): ";
    cin >> tournamentName;

    if (findTournament(tournamentName) != -1)
    {
        cout << "That tournament already exists." << endl;
        return;
    }

    tournaments[tournamentCount].name = tournamentName;
    tournaments[tournamentCount].entrantCount = 0;
    tournaments[tournamentCount].fixtureCount = 0;
    tournamentCount++;
    saveTournaments();

    cout << tournamentName << " created." << endl;
}

void addToTournament()
{
    string tournamentName, playerName;

    cout << "Tournament name: ";
    cin >> tournamentName;

    int t = findTournament(tournamentName);
    if (t == -1)
    {
        cout << "No tournament called " << tournamentName << endl;
        return;
    }

    if (tournaments[t].fixtureCount > 0)
    {
        cout << "Fixtures are already made, so no more players can join." << endl;
        return;
    }

    if (tournaments[t].entrantCount == MAX_ENTRANTS)
    {
        cout << tournamentName << " is full." << endl;
        return;
    }

    cout << "Player name: ";
    cin >> playerName;

    if (!playerExists(playerName))   // Gary's function
    {
        cout << playerName << " isn't a player. Add them in Player Profiles first." << endl;
        return;
    }

    for (int i = 0; i < tournaments[t].entrantCount; i++)
    {
        if (tournaments[t].entrants[i] == playerName)
        {
            cout << playerName << " is already in this tournament." << endl;
            return;
        }
    }

    tournaments[t].entrants[tournaments[t].entrantCount] = playerName;
    tournaments[t].entrantCount++;
    saveTournaments();

    cout << playerName << " added to " << tournamentName << "." << endl;
}

void startTournament()
{
    string tournamentName;
    cout << "Tournament name: ";
    cin >> tournamentName;

    int t = findTournament(tournamentName);
    if (t == -1)
    {
        cout << "No tournament called " << tournamentName << endl;
        return;
    }

    if (tournaments[t].entrantCount < 2)
    {
        cout << "A tournament needs at least 2 players." << endl;
        return;
    }

    tournaments[t].makeFixtures();
    saveTournaments();
    cout << "Fixtures made." << endl;
    tournaments[t].display();
}

void recordTournamentResult()
{
    string tournamentName, winner;
    int number;

    cout << "Tournament name: ";
    cin >> tournamentName;

    int t = findTournament(tournamentName);
    if (t == -1)
    {
        cout << "No tournament called " << tournamentName << endl;
        return;
    }

    cout << "Fixture number: ";
    cin >> number;

    // Fixtures are shown from 1, but the array starts at 0
    if (number < 1 || number > tournaments[t].fixtureCount)
    {
        cout << "No fixture with that number." << endl;
        return;
    }

    int f = number - 1;

    cout << "Winner: ";
    cin >> winner;

    if (winner != tournaments[t].fixtures[f].player1 && winner != tournaments[t].fixtures[f].player2)
    {
        cout << winner << " isn't playing in that match." << endl;
        return;
    }

    tournaments[t].fixtures[f].winner = winner;
    saveTournaments();
    cout << "Result saved." << endl;
}

void tournamentMenu(bool isAdmin)
{
    int choice = 0;

    while (choice != 6)   // stay in this menu until Back
    {
        cout << "\n----- TOURNAMENTS -----" << endl;
        cout << "1. View tournaments" << endl;
        cout << "2. Create tournament (admin)" << endl;
        cout << "3. Add player to tournament (admin)" << endl;
        cout << "4. Make fixtures (admin)" << endl;
        cout << "5. Record a result (admin)" << endl;
        cout << "6. Back" << endl;
        cout << "Enter choice: ";

        if (!(cin >> choice))   // typed letters instead of a number
        {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        if (choice == 1)
        {
            if (tournamentCount == 0)
                cout << "No tournaments yet." << endl;

            for (int i = 0; i < tournamentCount; i++)
            {
                tournaments[i].display();
            }
        }
        else if (choice >= 2 && choice <= 5 && !isAdmin)
        {
            cout << "Only admins can do that." << endl;
        }
        else if (choice == 2)
        {
            createTournament();
        }
        else if (choice == 3)
        {
            addToTournament();
        }
        else if (choice == 4)
        {
            startTournament();
        }
        else if (choice == 5)
        {
            recordTournamentResult();
        }
        else if (choice != 6)
        {
            cout << "Invalid selection!" << endl;
        }
    }
}
