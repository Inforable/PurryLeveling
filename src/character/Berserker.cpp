#include "character/Berserker.hpp"

Berserker::Berserker(const std::string &name)
    : Character(name)
{
}

void Berserker::levelUp()
{
    exp += 12;
    maxHP += 12;
    currentHP = maxHP;
}