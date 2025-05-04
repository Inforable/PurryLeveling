#include "item/Item.hpp"
using namespace std;

// FIXXXXXX
Item::Item(string id, string name, string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const vector<std::shared_ptr<Effect>> &effects)
{
    this->id = id;
    this->name = name;
    this->rarity = rarity;
    this->baseValuePhysical = baseValuePhysical;
    this->baseValueMagical = baseValueMagical;
    this->finalValuePhysical = finalValuePhysical;
    this->finalValueMagical = finalValueMagical;
    this->effects = effects;
}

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

vector<shared_ptr<Effect>> Item::getEffects() const
{
    return effects;
}

int Item::onDamageTaken(Unit *caster, Unit *target, int damage, bool isPhysical)
{
    return damage;
}
// bool Item::onEffectTaken(Unit *caster, Unit *target, std::shared_ptr<Effect> effect)
// {
//     return true;
// }
void Item::onTurnStart(Unit *target)
{
    // Default implementation does nothing
}
void Item::onTurnEnd(Unit *target)
{
    // Default implementation does nothing
}
