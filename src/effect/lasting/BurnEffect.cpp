#include "effect/lasting/BurnEffect.hpp"
#include "unit/Unit.hpp"
#include <iostream>


BurnEffect::BurnEffect(std::string name, std::string description, 
    int duration, bool isPhysical, bool isImmutable, float damageMultiplier) : 
    LastingEffect(name, description, EffectTag::BURN, duration, isPhysical, false, isImmutable), 
    damageMultiplier(damageMultiplier) {
}

BurnEffect::~BurnEffect() {
}

std::shared_ptr<Effect> BurnEffect::clone() const {
    return std::make_shared<BurnEffect>(*this);
}

bool BurnEffect::onTurnStart(Unit* target) {
    std::cout << target->onDamageTaken(nullptr, target->getEffectiveStats().getHPM()*damageMultiplier, isPhysical) << std::endl;
    return true;
}
