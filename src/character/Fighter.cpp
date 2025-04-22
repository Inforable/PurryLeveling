#include "character/Fighter.hpp"

Fighter::Fighter(const std::string &name)
    : Character(name)
{
}

void Fighter::levelUp()
{
    // placeholder
    exp += 10;
    maxHP += 10;
    currentHP = maxHP;
}