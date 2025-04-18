#include "inventory/Equipment.hpp"

Equipment::Equipment()
  : weapon(nullptr), armorHead(nullptr), armorBody(nullptr), armorFoot(nullptr), pendant(nullptr) {}

Equipment::~Equipment() {}

void Equipment::equip(Item* item) {
  std::string type = item->getType();

  if (type == "Weapon") weapon = item;
  else if (type == "ArmorHead") armorHead = item;
  else if (type == "ArmorBody") armorBody = item;
  else if (type == "ArmorFoot") armorFoot = item;
  else if (type == "Pendant") pendant = item;
  else std::cout << "Unknown equipment type: " << type << std::endl;
}

void Equipment::unequip(const std::string& itemType) {
  if (itemType == "Weapon") weapon = nullptr;
  else if (itemType == "ArmorHead") armorHead = nullptr;
  else if (itemType == "ArmorBody") armorBody = nullptr;
  else if (itemType == "ArmorFoot") armorFoot = nullptr;
  else if (itemType == "Pendant") pendant = nullptr;
  else std::cout << "Unknown equipment type: " << itemType << std::endl;
}

void Equipment::printEquipment() const {
  std::cout << "> EQUIPPED ITEM\n";
  std::cout << "===================[ Equipped Item ]====================\n";
  std::cout << "Weapon         : " << (weapon ? weapon->getName() : "-") << std::endl;
  std::cout << "Armor (Kepala) : " << (armorHead ? armorHead->getName() : "-") << std::endl;
  std::cout << "Armor (Badan)  : " << (armorBody ? armorBody->getName() : "-") << std::endl;
  std::cout << "Armor (Kaki)   : " << (armorFoot ? armorFoot->getName() : "-") << std::endl;
  std::cout << "Pendant        : " << (pendant ? pendant->getName() : "-") << std::endl;
}

Item* Equipment::getWeapon() const { return weapon; }
Item* Equipment::getArmorHead() const { return armorHead; }
Item* Equipment::getArmorBody() const { return armorBody; }
Item* Equipment::getArmorFoot() const { return armorFoot; }
Item* Equipment::getPendant() const { return pendant; }