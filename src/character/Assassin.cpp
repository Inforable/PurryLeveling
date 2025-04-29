#include "character/Assassin.hpp"

Assassin::Assassin(const std::string &name)
    : Character(name)
{
}

void Assassin::levelUp()
{
    exp += 8;
    maxHP += 8;
    currentHP = maxHP;
}