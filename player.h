/*
 * Project: Happiest Day
 * Author: Elizaveta Gamerova
 *
 * Description:
 * Declares the Player class.
 * Stores the player's health and inventory
 * and provides methods to manage them.
 */

#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include <vector>

using namespace std;

class Player {
private:
    int hp = 3;
    vector<string> inventory;

public:
    int getHP() const;

    // HEALTH SYSTEM
    void loseHP();

    // INVENTORY SYSTEM
    void addItem(const string& item);
    void removeItem(const string& item);
    bool hasItem(const string& item) const;
    void showInventory() const;
};

#endif
