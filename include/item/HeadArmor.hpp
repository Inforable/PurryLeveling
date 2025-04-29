#ifndef HEAD_ARMOR_HPP
#define HEAD_ARMOR_HPP

#include "Item.hpp"

class HeadArmor : public Item {
public:
    HeadArmor(string id, string name, string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const vector<string>& getEffects);
    ~HeadArmor();

    string getType() const override;
};

#endif
