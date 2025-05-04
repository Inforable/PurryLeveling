#include "item/Pendant.hpp"

using namespace std;

Pendant::Pendant(string id, string name, string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const vector<shared_ptr<Effect>>& effects)
    : Item(id, name, rarity, baseValuePhysical, baseValueMagical, finalValuePhysical, finalValueMagical, effects) {
}

Pendant::~Pendant() {
}

string Pendant::getType() const {
    return "Pendant";
}