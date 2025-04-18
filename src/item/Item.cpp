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

std::vector<Effect*> Item::getEffects() const {
  return effects;
}