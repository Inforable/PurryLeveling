#ifndef PENDANT_HPP
#define PENDANT_HPP

#include "Item.hpp"

class Pendant : public Item {
public:
    // ctor
    Pendant(std::string id, std::string name, std::string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const std::vector<std::shared_ptr<Effect>>& getEffects);

    // dtor
    ~Pendant();

    std::string getType() const override;
};

#endif