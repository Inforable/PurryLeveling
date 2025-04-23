#include "../../include/item/Armor.hpp"

Armor::Armor(string id, string name, string rarity, int baseValue, vector<string> effects)
    : Item(id, name, rarity, baseValue, effects) {
}

Armor::~Armor() {
}

string Armor::getType() const {
    return "Armor";
}