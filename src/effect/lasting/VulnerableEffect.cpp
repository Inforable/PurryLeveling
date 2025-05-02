#include "effect/lasting/VulnerableEffect.hpp"
#include "unit/Unit.hpp"
#include "battle/BattleManager.hpp"
#include <iostream>

VulnerableEffect::VulnerableEffect(std::string name, std::string description, int duration, bool isImmutable, float multiplier) 
: LastingEffect(name, description, EffectTag::VULNERABLE, duration, true, false, isImmutable), multiplier(multiplier)
{

}

std::shared_ptr<Effect> VulnerableEffect::clone() const {
    return std::make_shared<VulnerableEffect>(*this);
}

VulnerableEffect::~VulnerableEffect() {
}

int VulnerableEffect::onDamageTaken(Unit* caster, Unit* target, int damage, bool isPhysical) {
    target->getBattleManager()->notifyEffectActivated(target, clone());
    std::cout << "DEBUG VULNERABLE" << multiplier << std::endl;
    return damage * (1+multiplier);
}
