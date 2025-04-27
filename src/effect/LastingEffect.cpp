#include "LastingEffect.hpp"

LastingEffect::LastingEffect(std::string name, std::string description, EffectTag effectTag, int duration, bool isPhysical, bool isBuff, bool isImmutable) 
    : Effect(name, description, effectTag, isPhysical, isBuff), duration(duration), remainingDuration(duration), isImmutable(isImmutable) {
}

LastingEffect::~LastingEffect() {
}

void LastingEffect::apply(Unit* caster, Unit* target) {
    // Apply the effect to the target unit
    bool a = target->onEffectTaken(caster, this);
}

void LastingEffect::decrementDuration() {
    if (remainingDuration > 0) {
        remainingDuration--;
    }
    if (remainingDuration == 0) {

    }
}

bool LastingEffect::isExpired() const {
    return remainingDuration <= 0;
}

void LastingEffect::onEffectDispersed(Unit* target, bool isPurify) {
    if (!isImmutable && !isBuff && isPurify) remove(target);
    if (!isImmutable && isBuff && !isPurify) remove(target);
}