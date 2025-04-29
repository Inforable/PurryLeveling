#include "../../include/item/Weapon.hpp"

Weapon::Weapon(string id, string name, string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const vector<string>& effects)
    : Item(id, name, rarity, baseValuePhysical, baseValueMagical, finalValuePhysical, finalValueMagical, effects) {
}

Weapon::~Weapon() {
}

string Weapon::getType() const {
    return "Weapon";
}