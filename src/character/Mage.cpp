#include "character/Mage.hpp"

Mage::Mage(const std::string &name)
    : Character(name)
{
}

void Mage::levelUp()
{
    exp += 6;
    maxHP += 6;
    currentHP = maxHP;
}