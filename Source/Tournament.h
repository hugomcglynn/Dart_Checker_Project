//Tournament.h
// Brendan - Tournaments, clubs and leagues
#ifndef TOURNAMENT_H
#define TOURNAMENT_H

#include <string>

const int MAX_ENTRANTS = 8;
const int MAX_FIXTURES = 28;   // 8 players, everyone plays everyone once = 28 matches

// One match in a tournament
class Fixture
{
public:
    std::string player1;
    std::string player2;
    std::string winner;   // "" until the match is played
};

class Tournament
{
public:
    std::string name;
    std::string entrants[MAX_ENTRANTS];
    int entrantCount;
    Fixture fixtures[MAX_FIXTURES];
    int fixtureCount;

    void makeFixtures();   // everyone plays everyone once
    void display();        // fixtures, results and the champion
};

void loadTournaments();              // read tournaments.txt when the program starts
void tournamentMenu(bool isAdmin);   // 7. Tournaments

#endif
