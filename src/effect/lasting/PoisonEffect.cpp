#include "effect/lasting/PoisonEffect.hpp"
#include "unit/Unit.hpp"
#include <iostream>


PoisonEffect::PoisonEffect(std::string name, std::string description, 
    int duration, bool isPhysical, bool isImmutable, float damageMultiplier) : 
    LastingEffect(name, description, EffectTag::POISON, duration, isPhysical, false, isImmutable), 
    damageMultiplier(damageMultiplier) {
}

PoisonEffect::~PoisonEffect() {
}

std::shared_ptr<Effect> PoisonEffect::clone() const {
    return std::make_shared<PoisonEffect>(*this);
}

void PoisonEffect::apply(Unit* caster, Unit* target) {
    if (onEffectTaken(target, std::make_shared<PoisonEffect>(*this))) {
        if (isPhysical) {
            damage = caster->getEffectiveStats().getSTR()*damageMultiplier;
        } else {
            damage = caster->getEffectiveStats().getINT()*damageMultiplier;
        }

        target->addEffect(std::make_shared<PoisonEffect>(*this));
    }
}

bool PoisonEffect::onTurnStart(Unit* target) {
    std::cout << target->onDamageTaken(nullptr, damage) << std::endl;
    return true;
}
