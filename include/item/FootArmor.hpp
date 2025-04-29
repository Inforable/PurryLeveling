#ifndef FOOT_ARMOR_HPP
#define FOOT_ARMOR_HPP

#include "Item.hpp"

class FootArmor : public Item {
public:
    FootArmor(string id, string name, string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const vector<string>& getEffects);
    ~FootArmor();

    string getType() const override;
};

#endif
