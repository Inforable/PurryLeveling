#ifndef _EQUIPMENT_HPP
#define _EQUIPMENT_HPP

#include "item/Item.hpp"
#include <iostream>

class Equipment {
private:
  Item* weapon;
  Item* armorHead;
  Item* armorBody;
  Item* armorFoot;
  Item* pendant;

public:
  Equipment();
  ~Equipment();

  void equip(Item* item);              // Equip item sesuai type-nya
  void unequip(const std::string& itemType); // Unequip item berdasarkan type
  void printEquipment() const;

  Item* getWeapon() const;
  Item* getArmorHead() const;
  Item* getArmorBody() const;
  Item* getArmorFoot() const;
  Item* getPendant() const;
};

#endif