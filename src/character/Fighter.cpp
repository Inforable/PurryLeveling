#include "character/Fighter.hpp"

Fighter::Fighter(const std::string &name)
    : Character(name)
{
    // 600×100 sheet, 6 frames, center 24×24, play @6fps, display 125px
    initIdleFromSheet(
        "assets/images/unit/character/fighter/Soldier-Idle.png",
        100, 100, 6, 24, 24, 6.f, 125.f);
}

void Fighter::levelUp()
{
    // placeholder
    exp += 10;
    maxHP += 10;
    currentHP = maxHP;
}