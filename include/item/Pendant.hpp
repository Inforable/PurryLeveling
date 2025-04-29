#ifndef PENDANT_HPP
#define PENDANT_HPP

#include "Item.hpp"

class Pendant : public Item {
public:
    // ctor
    Pendant(string id, string name, string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const vector<string>& getEffects);

    // dtor
    ~Pendant();

    string getType() const override;
};

#endif