#include "character/Necromancer.hpp"

Necromancer::Necromancer(const std::string &name)
    : Character(name)
{
    // placeholder: reuse mage sheet until custom art
    initIdleFromSheet(
        "assets/images/unit/character/mage/Mage-Idle.png",
        21, 21, 4, 19, 19, 6.f, 125.f);
}

void Necromancer::levelUp()
{
    exp += 5;
    maxHP += 5;
    currentHP = maxHP;
}