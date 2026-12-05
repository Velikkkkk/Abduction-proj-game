/*
 * Project: Happiest Day
 * Author: Elizaveta Gamerova
 *
 * Description:
 * Declares the abstract Location class
 * and its derived Forest and Booth classes.
 * Provides a common interface for displaying
 * location names.
 *
 * Concepts:
 * Abstract Classes, Inheritance, Polymorphism
 */

#ifndef LOCATION_H
#define LOCATION_H

#include <string>

// CONCEPT: ABSTRACT CLASS
// Base interface for displaying game locations.
class Location {
protected:
    std::string name;

public:
    explicit Location(const std::string& locationName);
    std::string getName() const;

    // Displays any location title without moving story text.
    static void showLocationName(const std::string& title);

    // CONCEPT: POLYMORPHISM
    // Derived locations provide their own display method.
    virtual void showLocation() const = 0;
    virtual ~Location() = default;
};

// CONCEPT: INHERITANCE
class Forest : public Location {
public:
    Forest();
    void showLocation() const override;
};

// CONCEPT: INHERITANCE
class Booth : public Location {
public:
    Booth();
    void showLocation() const override;
};

#endif
