#include "../../include/item/Potion.hpp"

Potion::Potion(string id, string name, string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const vector<string>& effects)
    : Item(id, name, rarity, baseValuePhysical, baseValueMagical, finalValuePhysical, finalValueMagical, effects) {
}

Potion::~Potion() {
}

string Potion::getType() const {
    return "Potion";
}