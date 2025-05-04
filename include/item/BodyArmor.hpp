#ifndef BODY_ARMOR_HPP
#define BODY_ARMOR_HPP

#include "Item.hpp"

class BodyArmor : public Item {
public:
    BodyArmor(std::string id, std::string name, std::string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const std::vector<std::shared_ptr<Effect>>& getEffects);
    ~BodyArmor();

    std::string getType() const override;
};

#endif
