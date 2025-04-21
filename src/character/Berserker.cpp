#include "character/Berserker.hpp"

Berserker::Berserker(const std::string &name)
    : Character(name)
{
    // placeholder: reuse fighter sheet until custom art
    initIdleFromSheet(
        "assets/images/unit/character/fighter/Soldier-Idle.png",
        100, 100, 6, 24, 24, 6.f, 125.f);
}

void Berserker::levelUp()
{
    exp += 12;
    maxHP += 12;
    currentHP = maxHP;
}