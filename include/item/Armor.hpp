#ifndef ARMOR_HPP
#define ARMOR_HPP

#include "Item.hpp"

class Armor : public Item {
public:
    // ctor
    Armor(string id, string name, string rarity, int baseValue, vector<string> effects);

    // dtor
    ~Armor();

    string getType() const override;
};

#endif