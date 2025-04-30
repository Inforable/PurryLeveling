#include "../../include/item/Item.hpp"

Item::Item(std::string id, std::string name, std::string type, char rarity, int baseValue) : id(id), name(name), type(type), rarity(rarity), baseValue(baseValue) {}

Item::~Item() {}

string Item::getId() const
{
    return id;
}

string Item::getName() const
{
    return name;
}

string Item::getRarity() const
{
    return rarity;
}

int Item::getBaseValuePhysical() const
{
    return baseValuePhysical;
}

int Item::getBaseValueMagical() const
{
    return baseValueMagical;
}

int Item::getFinalValuePyhsical() const
{
    return finalValuePhysical;
}

int Item::getFinalValueMagical() const
{
    return finalValueMagical;
}

std::vector<std::shared_ptr<Effect>> Item::getEffects() const
{
    return effects;
}

int Item::onDamageTaken(Unit *caster, Unit *target, int damage)
{
    return damage;
}
bool Item::onEffectTaken(Unit *caster, Unit *target, std::shared_ptr<Effect> effect)
{
    return true;
}
void Item::onTurnStart(Unit *target)
{
    // Default implementation does nothing
}
void Item::onTurnEnd(Unit *target)
{
    // Default implementation does nothing
}