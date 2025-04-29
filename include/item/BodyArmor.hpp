#ifndef BODY_ARMOR_HPP
#define BODY_ARMOR_HPP

#include "Item.hpp"

class BodyArmor : public Item {
public:
    BodyArmor(string id, string name, string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const vector<string>& getEffects);
    ~BodyArmor();

    string getType() const override;
};

#endif
