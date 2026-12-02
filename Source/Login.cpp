//Login.cpp
// accounts.txt stores one account per line:   username password role
// e.g.   admin admin admin
// Passwords are plain text. Fine for a class project, but a real app
// would never store passwords like this.

#include <iostream>
#include <fstream>
#include <string>
#include "Login.h"

using namespace std;

const int MAX_ACCOUNTS = 20;

Account accounts[MAX_ACCOUNTS];   // every account
int accountCount = 0;             // how many slots of the array are in use

// Write every account to accounts.txt (replaces the old file)
void saveAccounts()
{
    ofstream file("accounts.txt");

    for (int i = 0; i < accountCount; i++)
    {
        file << accounts[i].username << " "
             << accounts[i].password << " "
             << accounts[i].role << endl;
    }
}

// Read accounts.txt into the array
void loadAccounts()
{
    ifstream file("accounts.txt");
    string username, password, role;

    accountCount = 0;

    while (file >> username >> password >> role)
    {
        if (accountCount < MAX_ACCOUNTS)
        {
            accounts[accountCount].username = username;
            accounts[accountCount].password = password;
            accounts[accountCount].role = role;
            accountCount++;
        }
    }

    // No file yet, so make a default admin so nobody gets locked out
    if (accountCount == 0)
    {
        accounts[0].username = "admin";
        accounts[0].password = "admin";
        accounts[0].role = "admin";
        accountCount = 1;
        saveAccounts();

        cout << "No accounts found. Made a default admin (username: admin, password: admin)." << endl;
    }
}

// Return the position of an account in the array, or -1 if it isn't there
int findAccount(string username)
{
    for (int i = 0; i < accountCount; i++)
    {
        if (accounts[i].username == username)
            return i;
    }
    return -1;
}

string login()
{
    int attempts = 0;

    while (attempts < 3)
    {
        string username, password;

        cout << "\nUsername: ";
        cin >> username;
        cout << "Password: ";
        cin >> password;

        int index = findAccount(username);

        if (index != -1 && accounts[index].password == password)
        {
            cout << "Welcome " << username << "! Logged in as " << accounts[index].role << "." << endl;
            return accounts[index].role;
        }

        attempts++;
        cout << "Wrong username or password. Tries left: " << 3 - attempts << endl;
    }

    cout << "Too many wrong tries." << endl;
    return "";
}

// Ask for the new account details and add it to the array
void addAccount()
{
    if (accountCount == MAX_ACCOUNTS)
    {
        cout << "Account list is full." << endl;
        return;
    }

    string username, password;
    char makeAdmin;

    cout << "New username (one word): ";
    cin >> username;

    if (findAccount(username) != -1)
    {
        cout << "That username is already taken." << endl;
        return;
    }

    cout << "Password (one word): ";
    cin >> password;
    cout << "Make this an admin? (y/n): ";
    cin >> makeAdmin;

    accounts[accountCount].username = username;
    accounts[accountCount].password = password;

    if (makeAdmin == 'y' || makeAdmin == 'Y')
        accounts[accountCount].role = "admin";
    else
        accounts[accountCount].role = "user";

    accountCount++;
    saveAccounts();
    cout << username << " added." << endl;
}

// Remove an account by username
void removeAccount()
{
    string username;
    cout << "Username to remove: ";
    cin >> username;

    int index = findAccount(username);

    if (index == -1)
    {
        cout << "No account called " << username << endl;
        return;
    }

    // Move every account after it one place to the left
    for (int i = index; i < accountCount - 1; i++)
    {
        accounts[i] = accounts[i + 1];
    }

    accountCount--;
    saveAccounts();
    cout << username << " removed." << endl;
}

void accountMenu()
{
    int choice = 0;

    while (choice != 4)   // stay in this menu until Back
    {
        cout << "\n----- MANAGE ACCOUNTS -----" << endl;
        cout << "1. View accounts" << endl;
        cout << "2. Add account" << endl;
        cout << "3. Remove account" << endl;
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
            // Show usernames and roles, never passwords
            cout << "\nAccounts:" << endl;
            for (int i = 0; i < accountCount; i++)
            {
                cout << i + 1 << ". " << accounts[i].username << " (" << accounts[i].role << ")" << endl;
            }
        }
        else if (choice == 2)
        {
            addAccount();
        }
        else if (choice == 3)
        {
            removeAccount();
        }
        else if (choice != 4)
        {
            cout << "Invalid selection!" << endl;
        }
    }
}