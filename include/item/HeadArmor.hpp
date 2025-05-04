#ifndef HEAD_ARMOR_HPP
#define HEAD_ARMOR_HPP

#include "Item.hpp"

class HeadArmor : public Item {
public:
    HeadArmor(std::string id, std::string name, std::string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const std::vector<std::shared_ptr<Effect>>& getEffects);
    ~HeadArmor();

    std::string getType() const override;
};

#endif
