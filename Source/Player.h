//Player.h
// Gary - Players and records
#ifndef PLAYER_H
#define PLAYER_H

#include <string>

// One player profile
class Player
{
public:
    int id;
    std::string name;
    int wins;
    int losses;

    void display();   // print this player's details on one line
};

#endif