#include "../../include/item/HeadArmor.hpp"

HeadArmor::HeadArmor(string id, string name, string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const vector<string>& effects)
    : Item(id, name, rarity, baseValuePhysical, baseValueMagical, finalValuePhysical, finalValueMagical, effects) {
}

HeadArmor::~HeadArmor() {}

string HeadArmor::getType() const {
    return "Armor_Head";
}