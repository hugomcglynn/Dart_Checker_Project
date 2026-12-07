//game.cpp
#include <iostream>
#include <string>
#include "Game.h"
#include "Score.h"
#include "PlayerRecords.h" //Gary added this

using namespace std;

const int MAX_PLAYERS = 8;

void playGame(int startingScore)
{
    string names[MAX_PLAYERS];
    int remScores[MAX_PLAYERS];
    int numPlayers = 0;

    
    while (numPlayers < 1 || numPlayers > MAX_PLAYERS)
    {
        cout << "How many players (1-8)? ";
        cin >> numPlayers;

        if (cin.fail())   // typed letters instead of a number
        {
            cin.clear();
            cin.ignore(1000, '\n');
            numPlayers = 0;   // not valid, so the loop asks again
        }
    }


    for (int i = 0; i < numPlayers; i++)
    {
        bool taken = true;

        while (taken)   // keep asking until the name isn't already in this game
        {
            cout << "Name of player " << i + 1 << ": ";
            cin >> names[i];

            taken = false;
            for (int j = 0; j < i; j++)   // check every name entered before this one
            {
                if (names[j] == names[i])
                    taken = true;
            }

            if (taken)
                cout << "That name is already in this game." << endl;
        }

        remScores[i] = startingScore;
    }

    cout << "\nRules: finish on exactly 0, and the last dart must be a double." << endl;
    cout << "For each dart, enter the number (0 = miss, 25 = bull), then S, D or T." << endl;

    int current = 0;          // whose turn it is
    bool gameOver = false;

    while (!gameOver)
    {
        cout << "\n" << names[current] << "'s turn (needs " << remScores[current] << ")" << endl;

        int scoreBeforeVisit = remScores[current];   // so we can reset on a bust
        int visit = 0;
        DartResult result = CONTINUE;

        for (int i = 0; i < 3; i++)
        {
            int number;
            char multiplier;
            bool valid = false;

            cout << "\nDart " << i + 1 << endl;

            // Keep asking until the dart is valid
            while (!valid)
            {
                cout << "Enter number (0 = miss, 25 = bull): ";
                cin >> number;

                if (cin.fail())   // typed letters instead of a number
                {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Please enter a number." << endl;
                }
                else
                {
                    cout << "Enter multiplier (S, D, T): ";
                    cin >> multiplier;

                    valid = isValidDart(number, multiplier);

                    if (!valid)
                        cout << "Invalid dart, try again." << endl;
                }
            }

            int dartScore = calculateDartScore(number, multiplier);
            visit = visit + dartScore;

            result = applyDart(remScores[current], dartScore, multiplier);

            if (result != CONTINUE)   // won or bust, so stop throwing
                break;
        }

         if (result == WIN)
        {
            cout << "\n" << names[current] << " checks out and WINS!" << endl;
            recordGame(names, numPlayers, names[current], startingScore);   // Gary: save the result
            gameOver = true;
        }
        else
        {
            if (result == BUST)
            {
                remScores[current] = scoreBeforeVisit;
                cout << "\nBUST! Score goes back to " << scoreBeforeVisit << endl;
            }
            else
            {
                cout << "\nVisit total: " << visit << "  Remaining: " << remScores[current] << endl;
            }

            // Next player, back to the first after the last one
            current++;
            if (current == numPlayers)
                current = 0;
        }
    }
}