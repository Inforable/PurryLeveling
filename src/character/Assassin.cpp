#include "character/Assassin.hpp"

Assassin::Assassin(const std::string &name)
    : Character(name)
{
    initIdleFromSheet(
        "assets/images/unit/character/assassin/Assassin-Idle.png",
        32, 32, 10, 32, 32, 8.f, 125.f);
}

void Assassin::levelUp()
{
    exp += 8;
    maxHP += 8;
    currentHP = maxHP;
}