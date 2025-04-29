#include "unit/mob/Mob.hpp"
#include "battle/battleManager.hpp"
#include <iostream>

Mob::Mob(std::string name, int level, int baseExp)
    : Unit(name, level, Tag::ENEMY), baseExpReward(baseExp) {}

Mob::~Mob() {}

int Mob::getExpReward() const {
    return baseExpReward;
}

void Mob::onDeath(Unit* killer) {
    std::cout << killer->getName();
}

void Mob::onTurnStart() {
    std::cout << "ON TURN START" << std::endl;
    attack(battleManager->getPlayerUnits().at(0));
}