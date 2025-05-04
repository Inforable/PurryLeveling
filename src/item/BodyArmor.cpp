#include "item/BodyArmor.hpp"

using namespace std;

BodyArmor::BodyArmor(string id, string name, string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const vector<shared_ptr<Effect>>& effects)
: Item(id, name, rarity, baseValuePhysical, baseValueMagical, finalValuePhysical, finalValueMagical, effects) {
}

BodyArmor::~BodyArmor() {}

string BodyArmor::getType() const {
    return "Armor_Body";
}
