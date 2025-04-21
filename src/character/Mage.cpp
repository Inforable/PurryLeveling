#include "character/Mage.hpp"

Mage::Mage(const std::string &name)
    : Character(name)
{
    initIdleFromSheet(
        "assets/images/unit/character/mage/Mage-Idle.png",
        21, 21, 4, 19, 19, 6.f, 125.f);
}

void Mage::levelUp()
{
    exp += 6;
    maxHP += 6;
    currentHP = maxHP;
}