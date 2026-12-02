//League.h
// Brendan - Tournaments, clubs and leagues
#ifndef LEAGUE_H
#define LEAGUE_H

#include <string>

const int MAX_LEAGUE_PLAYERS = 10;

// One row of a league table
class LeagueRow
{
public:
    std::string name;
    int played;
    int won;
};

class League
{
public:
    std::string name;
    LeagueRow table[MAX_LEAGUE_PLAYERS];
    int rowCount;

    int findRow(std::string playerName);   // position in the table, or -1
    void showTable();                      // print the table, top first
};

void loadLeagues();              // read leagues.txt when the program starts
void leagueMenu(bool isAdmin);   // 6. Leagues

#endif
