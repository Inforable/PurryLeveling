#ifndef WEAPON_HPP
#define WEAPON_HPP

#include "Item.hpp"

class Weapon : public Item {
public:
    // ctor
    Weapon(string id, string name, string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const vector<string>& getEffects);

    // dtor
    ~Weapon();

    string getType() const override;
};

#endif