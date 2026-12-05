/*
 * Project: Happiest Day
 * Author: Elizaveta Gamerova
 *
 * Description:
 * Declares the MainGame class.
 * Manages game state, player choices, locations,
 * inventory interactions, and story progression.
 */

#ifndef MAINGAME_H
#define MAINGAME_H

#include "Player.h"
#include "Ending.h"
#include "Location.h"

// MAIN GAME CLASS
// Controls game progression, player choices, and locations.
class MainGame {
private:

    // LOCATION TYPES
    // Represents the main locations in the game.
    enum class LocationType {
        Branch1,
        FirstForest,
        Booth,
        GhostForest,
        House,
        Endings
    };

    // GAME OBJECTS
    Player player;
    Ending ending;

    // GAME STATE
    // Controls the main game loop.
    bool running = true;

    // Controls access to the first forest.
    bool forestAvailable = true;

    // Tracks progress through the first forest.
    int forestStage = 0;

    // Prevents collecting Booth items more than once.
    bool boothItemsFound = false;

    // SECRET ENDING CONDITION
    // Stores an extra life without displaying it to the player.
    bool extraLife = false;

    // Tracks the player's current location.
    LocationType currentLocation = LocationType::Branch1;

    // CONCEPT: INHERITANCE
    // Forest and Booth inherit from the abstract Location class.
    Forest forest;
    Booth boothLocation;

    // CONCEPT: POLYMORPHISM
    // A base class pointer can refer to different derived locations.
    Location* activeLocation = nullptr;

    // PLAYER INPUT
    // Reads the player's numeric choice.
    int getChoice();

    // GAME INTERFACE
    // Displays the player's inventory and HP.
    void showLocationInfo() const;

    // Displays the game's title screen.
    void showTitle() const;

    // GAME LOCATIONS
    void branch1();
    void firstForest();
    void booth();
    void ghostForest();
    void house();

    // GAME ENDINGS
    // Handles the selection of three possible endings.
    void endingBranch();

public:

    // Starts the game and controls the main game loop.
    void start();
};

#endif
