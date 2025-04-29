#include "../../include/item/Item.hpp"

Item::Item(string id, string name, string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const vector<string>& effects) {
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

string Item::getId() const {
  return id;
}

string Item::getName() const {
  return name;
}

string Item::getRarity() const {
  return rarity;
}

int Item::getBaseValuePhysical() const {
  return baseValuePhysical;
}

int Item::getBaseValueMagical() const {
  return baseValueMagical;
}

int Item::getFinalValuePyhsical() const {
  return finalValuePhysical;
}

int Item::getFinalValueMagical() const {
  return finalValueMagical;
}

vector<string> Item::getEffects() const {
  return effects;
}