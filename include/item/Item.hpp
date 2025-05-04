#ifndef _ITEM_HPP
#define _ITEM_HPP

#include <string>
#include <vector>
#include "effect/Effect.hpp"

class Item
{
protected:
    std::string id;
    std::string name;
    std::string rarity; // E, D, C, B, A, S
    int baseValuePhysical;
    int baseValueMagical;
    int finalValuePhysical;
    int finalValueMagical;
    std::vector<std::shared_ptr<Effect>> effects;

public:
    // ctor
    Item(std::string id, std::string name, std::string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const std::vector<std::shared_ptr<Effect>>& effects);

    // dtor
    virtual ~Item();

    // Getter
    std::string getId() const;
    std::string getName() const;
    std::string getRarity() const;
    int getBaseValuePhysical() const;
    int getBaseValueMagical() const;
    int getFinalValuePyhsical() const;
    int getFinalValueMagical() const;
    // std::vector<std::shared_ptr<Effect>> getEffects() const;
    std::vector<std::shared_ptr<Effect>> getEffects() const;
    virtual int onDamageTaken(Unit *caster, Unit *target, int damage, bool isPhysical);
    // virtual bool onEffectTaken(Unit *caster, Unit *target, std::shared_ptr<Effect> effect);
    virtual void onTurnStart(Unit *target);
    virtual void onTurnEnd(Unit *target);

    virtual std::string getType() const = 0;
    // virtual void applyEffect() = 0;
};

#endif