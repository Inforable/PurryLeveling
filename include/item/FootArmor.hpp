#ifndef FOOT_ARMOR_HPP
#define FOOT_ARMOR_HPP

#include "Item.hpp"
#include "effect/Effect.hpp"

class FootArmor : public Item {
public:
    FootArmor(std::string id, std::string name, std::string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const std::vector<std::shared_ptr<Effect>>& getEffects);
    ~FootArmor();

    std::string getType() const override;
};

#endif
