#include "item/Item.hpp"

Item::Item(std::string id, std::string name, std::string type, char rarity, int baseValue)
  : id(id), name(name), type(type), rarity(rarity), baseValue(baseValue) {}

Item::~Item() {}

std::string Item::getId() const {
  return id;
}

std::string Item::getName() const {
  return name;
}

std::string Item::getType() const {
  return type;
}

char Item::getRarity() const {
  return rarity;
}

int Item::getBaseValue() const {
  return baseValue;
}

std::vector<std::shared_ptr<Effect>> Item::getEffects() const {
  return effects;
}

int Item::onDamageTaken(Unit* caster, Unit* target, int damage, bool isPhysical) {
  return damage;
}
bool Item::onEffectTaken(Unit* caster, Unit* target, std::shared_ptr<Effect> effect) {
  return true;
}
void Item::onTurnStart(Unit* target) {
  // Default implementation does nothing
}
void Item::onTurnEnd(Unit* target) {
  // Default implementation does nothing
}