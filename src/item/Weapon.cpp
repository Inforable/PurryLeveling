#include "../../include/item/Weapon.hpp"

Weapon::Weapon(string id, string name, string rarity, int baseValue, vector<string> effects)
    : Item(id, name, rarity, baseValue, effects) {
}

Weapon::~Weapon() {
}

string Weapon::getType() const {
    return "Weapon";
}