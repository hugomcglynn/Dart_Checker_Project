//PlayerRecords.h
// Gary - Players and records
#ifndef PLAYERRECORDS_H
#define PLAYERRECORDS_H

#include <string>

void loadPlayers();                // read players.txt when the program starts
void playerMenu(bool isAdmin);     // 4. Player Profiles
void showHistory();                // 2. Game History
void showLeaderboard();            // 3. Leaderboards
bool playerExists(std::string name);   // for Brendan's clubs, leagues and tournaments

// Called by game.cpp when someone wins
void recordGame(std::string names[], int numPlayers, std::string winner, int startingScore);

#endif