/*
 * Project: Happiest Day
 * Author: Elizaveta Gamerova
 *
 * Description:
 * Implements location constructors and methods.
 * Displays location names and overrides
 * virtual methods for Forest and Booth.
 *
 * Concepts:
 * Inheritance and Polymorphism
 */

#include "Location.h"
#include <iostream>

using namespace std;

Location::Location(const string& locationName)
    : name(locationName) {
}

string Location::getName() const {
    return name;
}

// LOCATION NAME
void Location::showLocationName(const string& title) {
    cout << "\n================================\n";
    cout << "          " << title << "\n";
    cout << "================================\n";
}

// FOREST
Forest::Forest() : Location("FOREST") {
}

void Forest::showLocation() const {
    showLocationName(name);
}

// BOOTH
Booth::Booth() : Location("BOOTH") {
}

void Booth::showLocation() const {
    showLocationName(name);
}
