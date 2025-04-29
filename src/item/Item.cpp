#include "../../include/item/Item.hpp"

Item::Item(string id, string name, string rarity, int baseValue, vector<string> effects) {
  this->id = id;
  this->name = name;
  this->rarity = rarity;
  this->baseValue = baseValue;
  this->effects = effects;
}

Item::~Item() {}

string Item::getId() const {
  return id;
}

string Item::getName() const {
  return name;
}

string Item::getRarity() const {
  return rarity;
}

int Item::getBaseValue() const {
  return baseValue;
}

vector<string> Item::getEffects() const {
  return effects;
}