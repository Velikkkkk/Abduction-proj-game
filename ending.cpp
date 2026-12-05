/*
 * Project: Happiest Day
 * Author: Elizaveta Gamerova
 *
 * Description:
 * Implements the three game endings.
 * Displays different outcomes based on
 * the player's decisions during the story.
 */

#include "Ending.h"
#include <iostream>

using namespace std;

// ENDING 1
// Player uses the weapon.
void Ending::end1() {
    cout << "\n================================\n";
    cout << "             ENDING 1\n";
    cout << "================================\n";
    cout << "You accept defeat.\n";
    cout << "Your character fades into the game's code, and Justice takes your place.\n";
    cout << "Through the screen, you watch him leave in your body.\n";
    cout << "\nTHE END\n";
}

// ENDING 2
// Player chooses to do nothing.
void Ending::end2() {
    cout << "\n================================\n";
    cout << "             ENDING 2\n";
    cout << "================================\n";
    cout << "You gather the courage to face Justice.\n";
    cout << "Unfortunately, you can't bring yourself to defeat him.\n";
    cout << "Your character fades into the game's code, and Justice takes your place.\n";
    cout << "Through the screen, you watch him leave in your body.\n";
    cout << "\nTHE END\n";
}

// ENDING 3
// Secret ending 
void Ending::end3() {
    cout << "\n================================\n";
    cout << "             ENDING 3\n";
    cout << "================================\n";
    cout << "Your character fades into the game's code, and Justice takes your place.\n";
    cout << "Through the screen, you watch him leave in your body.\n";
    cout << "But a moment later, a message appears above you: EXTRA LIFE.\n";
    cout << "So that letter really did matter.\n";
    cout << "You get back up. Justice returns, and you stand up to him.\n";
    cout << "To your surprise, you win.\n";
    cout << "You return to your body and watch as the lost souls are restored.\n";
    cout << "\nTHE END\n";
}
