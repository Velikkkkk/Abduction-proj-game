#include "Item.h"

// ITEM CONSTRUCTOR
Item::Item(const string& name) {
    this->name = name;
}

// RETURNS ITEM NAME
string Item::getName() const {
    return name;
}

// CONCEPT: OPERATOR OVERLOADING

bool Item::operator==(const Item& other) const {
    return name == other.name;
}

bool Item::operator!=(const Item& other) const {
    return name != other.name;
}

bool Item::operator<(const Item& other) const {
    return name < other.name;
}