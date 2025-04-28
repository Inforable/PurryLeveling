#include "unit/mob/Mob.hpp"
#include <iostream>

Mob::Mob(std::string name, int level, int baseExp)
    : Unit(name, level), baseExpReward(baseExp) {}

Mob::~Mob() {}

int Mob::getExpReward() const {
    return baseExpReward;
}

void Mob::onDeath(Unit* killer) {
    std::cout << killer->getName();
}