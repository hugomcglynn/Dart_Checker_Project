//Club.h
// Brendan - Tournaments, clubs and leagues
#ifndef CLUB_H
#define CLUB_H

#include <string>

const int MAX_MEMBERS = 10;

class Club
{
public:
    std::string name;
    std::string members[MAX_MEMBERS];   // player names
    int memberCount;

    void display();   // print the club and its members
};

void loadClubs();                                 // read clubs.txt when the program starts
void clubMenu(bool isAdmin);                      // 5. Clubs
std::string findClubOf(std::string playerName);   // used by Gary's leaderboard

#endif
