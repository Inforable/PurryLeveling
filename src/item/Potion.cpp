#include "item/Potion.hpp"

using namespace std;

Potion::Potion(string id, string name, string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const vector<shared_ptr<Effect>>& effects)
    : Item(id, name, rarity, baseValuePhysical, baseValueMagical, finalValuePhysical, finalValueMagical, effects) {
}

Potion::~Potion() {
}

string Potion::getType() const {
    return "Potion";
}