#ifndef POTION_HPP
#define POTION_HPP

#include "Item.hpp"

class Potion : public Item {
public:
    // ctor
    Potion(std::string id, std::string name, std::string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const std::vector<std::shared_ptr<Effect>>& getEffects);

    // dtor
    ~Potion();

    std::string getType() const override;
};

#endif