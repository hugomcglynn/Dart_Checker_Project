//Player.cpp
// Gary - Players and records
#include <iostream>
#include "Player.h"

using namespace std;

void Player::display()
{
    cout << "ID: " << id << " | " << name
         << " | Wins: " << wins << " | Losses: " << losses << endl;
}