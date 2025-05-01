#ifndef POTION_HPP
#define POTION_HPP

#include "Item.hpp"

class Potion : public Item {
public:
    // ctor
    Potion(string id, string name, string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const vector<string>& getEffects);

    // dtor
    ~Potion();

    string getType() const override;
};

#endif