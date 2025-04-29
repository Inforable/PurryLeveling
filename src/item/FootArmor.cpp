#include "../../include/item/FootArmor.hpp"

FootArmor::FootArmor(string id, string name, string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const vector<string>& effects)
: Item(id, name, rarity, baseValuePhysical, baseValueMagical, finalValuePhysical, finalValueMagical, effects) {
}

FootArmor::~FootArmor() {}

string FootArmor::getType() const {
    return "Armor_Foot";
}
