#include "character/Necromancer.hpp"

Necromancer::Necromancer(const std::string &name)
    : Character(name)
{
}

void Necromancer::levelUp()
{
    exp += 5;
    maxHP += 5;
    currentHP = maxHP;
}