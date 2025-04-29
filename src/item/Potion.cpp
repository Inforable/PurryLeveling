#include "../../include/item/Potion.hpp"

Potion::Potion(string id, string name, string rarity, int baseValue, vector<string> effects)
    : Item(id, name, rarity, baseValue, effects) {
}

Potion::~Potion() {
}

string Potion::getType() const {
    return "Potion";
}