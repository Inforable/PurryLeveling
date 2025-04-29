#include "../../include/item/Pendant.hpp"

Pendant::Pendant(string id, string name, string rarity, int baseValue, vector<string> effects)
    : Item(id, name, rarity, baseValue, effects) {
}

Pendant::~Pendant() {
}

string Pendant::getType() const {
    return "Pendant";
}