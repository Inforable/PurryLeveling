#include "effect/lasting/SleepEffect.hpp"


SleepEffect::SleepEffect(std::string name, std::string description, 
    int duration, bool isPhysical, bool isBuff, bool isImmutable) : 
    LastingEffect(name, description, EffectTag::SLEEP, duration, isPhysical, isBuff, isImmutable)
{
}

SleepEffect::~SleepEffect() {
}

bool SleepEffect::onTurnStart(Unit* target) {
    return false;
}

int SleepEffect::onDamageTaken(Unit* caster, Unit* target, int damage) {
    if (caster != nullptr) {
        remove(target);
    }
    return damage;
}
