#include "mob/Mob.hpp"

Mob::Mob(std::string name, int level, int baseExp)
    : Unit(name, level), baseExpReward(baseExp) {}

Mob::~Mob() {}

int Mob::getExpReward() const {
    return baseExpReward;
}

void Mob::onDeath(Unit* killer) {
    // Optional: bisa override di subclass untuk efek khusus saat mati
    // Tapi default-nya tidak melakukan apapun
}