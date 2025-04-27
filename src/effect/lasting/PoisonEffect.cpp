#include "PoisonEffect.hpp"


PoisonEffect::PoisonEffect(std::string name, std::string description, 
    int duration, int percentage, int damage, bool isPhysical, bool isBuff, bool isImmutable) : 
    LastingEffect(name, description, EffectTag::POISON, duration, isPhysical, isBuff, isImmutable), 
    percentage(percentage), damage(damage) {
}

PoisonEffect::~PoisonEffect() {
}

void PoisonEffect::apply(Unit* caster, Unit* target) {
    // Apply the poison effect to the target unit
    LastingEffect::apply(caster, target);
    // Apply the damage over time effect
    target->onDamageTaken(nullptr, damage * percentage / 100);
}

void PoisonEffect::remove(Unit* target) {
    target->removeEffect(this);
}