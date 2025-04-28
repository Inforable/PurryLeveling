#include "PoisonEffect.hpp"


PoisonEffect::PoisonEffect(std::string name, std::string description, 
    int duration, bool isPhysical, bool isBuff, bool isImmutable, float damageMultiplier, int damage) : 
    LastingEffect(name, description, EffectTag::POISON, duration, isPhysical, isBuff, isImmutable), 
    damageMultiplier(damageMultiplier), damage(damage) {
}

PoisonEffect::~PoisonEffect() {
}

void PoisonEffect::apply(Unit* caster, Unit* target) {
    if (onEffectTaken(target, this)) {
        if (isPhysical) {
            damage = caster->getEffectiveStats().getSTR()*damageMultiplier;
        } else {
            damage = caster->getEffectiveStats().getINT()*damageMultiplier;
        }

        target->addEffect(this);
    }
}

bool PoisonEffect::onTurnStart(Unit* target) {
    target->onDamageTaken(nullptr, damage);
    return true;
}
