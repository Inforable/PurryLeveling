#include "unit/mob/Mob.hpp"
#include "battle/BattleManager.hpp"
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

void Mob::attack(Unit* target) {
    std::cout << "SERANG!!" << std::endl;
    battleManager->notifyBasicAttack(this, target);
    int damage = getEffectiveStats().getSTR();
    damage = target->onDamageTaken(this, damage);

}