/*
 * Project: Happiest Day
 * Author: Elizaveta gamerova
 *
 * Description:
 * Creates a MainGame object and starts the game.
 */

#include "MainGame.h"

#include <iostream>
#include <limits>
#include <string>

using namespace std;

// GET CHOICE
// Reads the player's numeric choice.
int MainGame::getChoice() {
    int choice;

    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1;
    }
    return choice;
}

// LOCATION INFO
// Displays inventory and health.
void MainGame::showLocationInfo() const {
    player.showInventory();
    cout << "HP: " << player.getHP() << "\n\n";
}

// TITLE
void MainGame::showTitle() const {
    cout << "\n================================\n";
    cout << "          Happiest Day\n";
    cout << "================================\n";
    cout << "[A loose retelling of episode 4, season 1 of Abduction.]\n";
    cout << "[You are the player]\n";
    cout << "[And Danya is your conspiracy-theorist assistant]\n";
    cout << "[He can help you. Don’t be mean to him.]\n\n";
    cout << "1. Start\n";
    cout << "0. Exit\n";
    cout << "> ";
}

// BRANCH 1
void MainGame::branch1() {
    Location::showLocationName("PRESTORY");

    showLocationInfo();
    cout << "What a wonderful day! Our friend is coming back today!\n";
    cout << "Let's throw him a party!\n";
    cout << "We already have a cake, but we still need candles for it.\n";
    cout << "Unfortunately, we lost them in the forest.\n";
    cout << "I also wrote him a beautiful song, but a dog stole the sheet music!\n";
    cout << "You'll help us find everything, right?\n";
    cout << "Danya: Well... I guess we don't really have a choice, do we?\n\n";
    cout << "[Where do you want to go?]\n\n";
    cout << "1. Forest\n";
    cout << "2. Booth\n";
    cout << "0. Exit\n";
    cout << "> ";

    int choice = getChoice();
    if (forestAvailable) {
        if (choice == 1) {
            currentLocation = LocationType::FirstForest;
        }
        else if (choice == 2) {
            cout << "\n[You cannot enter the Booth yet.]\n";
            cout << "Ahead of you is a forest, and to your right is a booth.\n";
            cout << "Somehow, you feel you need to enter the forest first.\n";
            cout << "You are redirected to the Forest.\n";
            cout << "Your legs won't obey you, and you walk into the forest.\n";
            cout << "This seems to be Danya's doing.\n";
            currentLocation = LocationType::FirstForest;
        }
        else if (choice == 0) {
            running = false;
        }
        else {
            cout << "\nInvalid choice. Try again.\n";
        }
    }
    else {
        if (choice == 1) {
            cout << "\nThe Forest is no longer accessible.\n";
        }
        else if (choice == 2) {
            currentLocation = LocationType::Booth;
        }
        else if (choice == 0) {
            running = false;
        }
        else {
            cout << "\nInvalid choice. Try again.\n";
        }
    }
}

// FIRST FOREST
// forestStage tracks progress inside the forest.
void MainGame::firstForest() {

    // STAGE 0: FOREST ENTRANCE
    if (forestStage == 0) {

        // CONCEPT: POLYMORPHISM
        // Calls Forest::showLocation() through a Location pointer.
        activeLocation = &forest;
        activeLocation->showLocation();

        cout << "[You enter the forest. It's rather dark.]\n";
        cout << "Like a true professional, you immediately find two candles.\n";
        cout << "[You found:]\n[+ 2 Candles]\n\n";
        cout << "A little farther on, you notice another candle up in a tree.\n";
        cout << "Unfortunately, an aggressive wolf is guarding the tree.\n";
        cout << "Luckily, there's a stick and a stone at your feet.\n";
        cout << "[You take:]\n[+ Stone]\n[+ Stick]\n\n";


        player.addItem("Candle");
        player.addItem("Candle");
        player.addItem("Stone");
        player.addItem("Stick");

        forestStage = 1;
    }

    // STAGE 1: WOLF ENCOUNTER
    if (forestStage == 1) {
        showLocationInfo();

        cout << "[A wolf is blocking your way to the candle.\n";
        cout << "Danya: I think you should use the stick.\n\n";
        cout << "[What do you want to use?]\n";
        cout << "1. Use stone\n";
        cout << "2. Use stick\n";
        cout << "> ";


        int choice = getChoice();

        if (choice == 1 && player.hasItem("Stone")) {
            cout << "\nDanya: No, no, NO! WHAT ARE YOU-\n";
            cout << "[You use the stone.]\n";
            cout << "Behind the glass, Danya winces at the wolf's distressed whimper.\n";
            // Both objects are discarded after the encounter, as in the story notes.
            player.removeItem("Stone");
            player.removeItem("Stick");
            forestStage = 2;
        } else if (choice == 2 && player.hasItem("Stick")) {
            cout << "\n[You use the stick to distract the wolf. It walks away.]\n";
            cout << "Danya nods approvingly: Great! Let's keep going.\n";
            // Both objects are discarded after the encounter, as in the story notes.
            player.removeItem("Stick");
            player.removeItem("Stone");
            forestStage = 2;
        } else {
            cout << "\nInvalid choice. Try again.\n";
            return;
        }
    }

    // STAGE 2: THE NOTE
    if (forestStage == 2) {
        Location::showLocationName("THE LONELY TREE");
        cout << "In the distance, you spot a note attached to a tree.\n";
        cout << "There's probably nothing important in it-\n";
        cout << "Danya: Ooh, I bet it's really important! We have to get it!\n\n";
        cout << "...\n";
        cout << "[Do you want to go over to the tree?]\n";
        cout << "1. Read the note\n";
        cout << "2. Ignore the note\n";
        cout << "> ";
        int choice = getChoice();

        if (choice == 1) {
            cout << "\n[The note only contains a drawing of a creature in a white mask.]\n";
            cout << "But suddenly, a spider attacks you!\n";
            cout << "You're so startled that you lose one heart.\n";
            cout << "Be more careful next time.\n";
            cout << "Danya just shrugs.\n";
            player.loseHP();
            player.addItem("Spider");
            cout << "\n[You caught the Spider!]\n";
            cout << "[+ Spider]\n\n";
            forestStage = 3;
        } else if (choice == 2) {
            cout << "\n[You walk away from the note, deciding that plot details are silly.]\n";
            cout << "Danya looks disappointed.\n";
            forestStage = 3;
        } else {
            cout << "\nInvalid choice. Try again.\n";
            return;
        }
    }

    // STAGE 3: MOVING FORWARD
    if (forestStage == 3) {
        cout << "\n";
        cout << "You head away from the forest.\n";
        cout << "You've made it out. There's definitely nothing left for you to do there.\n";
        cout << "Danya: So, next we need to get to the booth.\n\n";
        cout << "1. Continue to the Booth\n";
        cout << "> ";
        int choice = getChoice();

        if (choice == 1) {
            forestAvailable = false;
            currentLocation = LocationType::Booth;
        }
        else {
            cout << "\nInvalid choice. Try again.\n";
        }
    }
}

// BOOTH
void MainGame::booth() {

    // CONCEPT: POLYMORPHISM
    // Calls Booth::showLocation() through the Location pointer.
    activeLocation = &boothLocation;
    activeLocation->showLocation();
    // Items can only be collected once.
    if (!boothItemsFound) {
        cout << "As you approach the booth, you spot a huge, angry dog lying nearby.\n";
        cout << "Luckily, it seems to be asleep for now.\n";
        cout << "The sheet music you need is right next to the booth.\n";
        cout << "On the way, Danya gathers a pile of scattered objects.\n";
        cout << "Danya: Hey, you never know when these might come in handy.\n\n";
        cout << "[You found:]\n";
        cout << "[+ Duct Tape]\n[+ Radio]\n[+ Hockey Stick]\n[+ Rubber Duck]\n\n";
        player.addItem("Duct Tape");
        player.addItem("Radio");
        player.addItem("Hockey Stick");
        player.addItem("Rubber Duck");
        boothItemsFound = true;
    }
    showLocationInfo();
    cout << "[What do you want to do?]\n";
    cout << "1. Stealth\n";
    // Spider option requires Spider in the inventory.
    if (player.hasItem("Spider")) {
        cout << "2. Use Spider\n";
    }
    cout << "> ";
    int choice = getChoice();

    // OPTION 1: STEALTH
    if (choice == 1) {
        cout << "\nYou sneak toward the booth without being noticed.\n";
        cout << "You snatch the sheet music right from under the dog's nose.\n";
        cout << "Unfortunately, the dog still notices you and bites you.\n";
        cout << "But at least you have the notes now.\n";
        cout << "Whatever else was inside the booth stays there.\n\n";
        player.addItem("Notes");
        player.loseHP();
        cout << "[You found: Notes]\n[You lost: 1 HP]\n\n";
        showLocationInfo();
        currentLocation = LocationType::GhostForest;
    }

    // OPTION 2: USE SPIDER
    else if (choice == 2 && player.hasItem("Spider")) {
        cout << "\nDanya combines the radio, the spider, and the duct tape\n";
        cout << "from your inventory. He sends his invention toward the dog.\n";
        cout << "The way to the booth is clear.\n";
        cout << "You calmly take the sheet music and notice something else inside.\n";
        cout << "Danya: Ooh, take it! Take it! I'm sure it'll be useful!\n";
        cout << "At his insistence, you reach into the booth and find a key.\n";
        cout << "While you're distracted, the dog breaks the radio and attacks.\n";
        cout << "You run away.\n\n";
        player.addItem("Notes");
        player.addItem("Key");
        player.removeItem("Radio");
        player.removeItem("Duct Tape");
        player.loseHP();
        cout << "[You found: Notes, Key]\n[You lost: 1 HP]\n\n";
        showLocationInfo();
        currentLocation = LocationType::GhostForest;
    }
    else {
        cout << "\nInvalid choice. Try again.\n";
    }
}

// GHOST FOREST
void MainGame::ghostForest() {

    int i = 30;
    Location::showLocationName("GHOST FOREST");
    cout << "You enter a frightening forest and realize you're not alone.\n";
    cout << "Ghosts float all around you, clearly trying to show you the way.\n";
    cout << "Danya: That could be a trap. There might be a trick behind the trick!\n";
    cout << "But you also notice a path leading toward a house.\n\n";
    showLocationInfo();
    int choice;
    do {
        cout << "[Time remaining: " << i << "]\n\n";
        cout << "[What do you want to do?]\n";
        cout << "1. Follow the ghosts (-20 time)\n";
        cout << "2. To hell with everyone! (-10 time)\n";
        cout << "> ";
        choice = getChoice();
        if (choice != 1 && choice != 2) {
            cout << "\nInvalid choice. Try again.\n";
        }
    } while (choice != 1 && choice != 2);

    // OPTION 1: FOLLOW THE GHOST
    if (choice == 1) {
        i -= 20;
        cout << "\n[You follow the ghosts deeper into the woods.]\n";
        cout << "Soon you realize they have led you to a weapon.\n";
        cout << "[You pick it up and run back.]\n";
        player.addItem("Weapon");
        cout << "[You found: Weapon]\n\n";
    }

    // OPTION 2: WALK TO THE HOUSE
    else {
        i -= 10;
        cout << "\nIgnoring the hints, you run straight toward the house.\n\n";
    }

    // MAILBOX EVENT
    cout << "Near the gate stands an old mailbox, locked shut.\n";
    cout << "Danya: There might be something important in there!\n";
    cout << "Come on, let's open it. Just one last time!\n\n";

    // Check if the player has a key.
    if (player.hasItem("Key")) {
        do {
            cout << "[Time remaining: " << i << "]\n\n";
            cout << "[What do you want to do?]\n";
            cout << "1. Open the mailbox\n";
            cout << "2. Ignore the mailbox\n";
            cout << "> ";
            choice = getChoice();
            if (choice != 1 && choice != 2) {
                cout << "\nInvalid choice. Try again.\n\n";
            }
        } while (choice != 1 && choice != 2);

        // OPEN MAILBOX
        if (choice == 1) {
            i -= 5;
            cout << "\nYou use your key to open the mailbox.\n";
            cout << "Inside, you discover an old letter.\n\n";
            cout << "The note says:\n";
            cout << "\"Want to apologize to an old friend?\"\n";
            cout << "Answer: _ _ _ _ _\n\n";
            cout << "[Time remaining: " << i << "]\n";
            cout << "Type a word:  ";
            string word;
            cin >> word;
            i -= 5;

            // SECRET ENDING CONDITION
            // A correct answer unlocks an extra life.
            // The reward is hidden from the player.
             if (word == "sorry" || word == "Sorry" || word == "SORRY"){
                extraLife = true;
            }
            cout << "\nYou close the mailbox.\n";
        }
        else {
            i -= 5;
            cout << "\nYou leave the mailbox untouched.\n";
        }
    }
    else {
        // Player cannot open the mailbox without a key.
        i -= 5;
        cout << "[You don't have a key to open it.]\n";
    }

    // FINAL TRANSITION
    cout << "\n[You reach the house.]\n";
    cout << "1. Enter the house\n";
    cout << "> ";

    do {
        choice = getChoice();

        if (choice != 1) {
            cout << "\nInvalid choice. Try again.\n";
            cout << "> ";
        }
    } while (choice != 1);

    currentLocation = LocationType::House;
}

// HOUSE
void MainGame::house() {
    Location::showLocationName("HOUSE");
    showLocationInfo();
    cout << "You enter the house as time is running out.\n";
    cout << "You place the candles you've collected on the cake\n";
    cout << "and set the sheet music on the piano.\n";
    cout << "The room now looks festive, but strangely frightening.\n\n";
    cout << "You have reached the final part of your journey.\n\n";

    cout << "1. Continue\n";
    cout << "> ";

    int choice = getChoice();

    if (choice == 1) {
        currentLocation = LocationType::Endings;
    }
    else {
        cout << "\nInvalid choice. Try again.\n";
    }
}

// FINAL CHOICE
void MainGame::endingBranch() {
    Location::showLocationName("FINAL");
    showLocationInfo();

    cout << "Justice is standing right in front of you.\n";
    cout << "He plans to take over your body and escape.\n";
    cout << "You can feel yourself growing weaker in the darkness.\n";
    cout << "Justice declares that he is the final boss.\n";
    cout << "To get back, you'll have to defeat him.\n\n";

    cout << "[What do you want to do?]\n\n";

    cout << "What do you want to do?\n\n";
    cout << "1. Do Nothing\n";
    if (player.hasItem("Weapon")) {
        cout << "2. Use Weapon\n";
    }
    if (extraLife) {
        cout << "3. No. I'll stand my ground until the end.\n";
    }

    cout << "> ";

    int choice = getChoice();

    if (choice == 1) {

        // Normal ending.
        ending.end2();
        running = false;
    }
    else if (choice == 2 && player.hasItem("Weapon")) {
        // Weapon ending.
        ending.end1();
        running = false;
    }
    else if (choice == 3 && extraLife) {

        // Secret ending.
        ending.end3();
        running = false;
    }
    else {
        cout << "\nInvalid choice. Try again.\n";
    }
}

// START GAME
// Controls the main game loop and location transitions.
void MainGame::start() {
    showTitle();
    int choice = getChoice();
    if (choice != 1) {
        cout << "\nGame closed.\n";
        return;
    }
    while (running) {
        switch (currentLocation) {
            case LocationType::Branch1:
                branch1();
                break;
            case LocationType::FirstForest:
                firstForest();
                break;

            case LocationType::Booth:
                booth();
                break;
            case LocationType::GhostForest:
                ghostForest();
                break;

            case LocationType::House:
                house();
                break;
            case LocationType::Endings:
                endingBranch();
                break;
        }
    }
}
