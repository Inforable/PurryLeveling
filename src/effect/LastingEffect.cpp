#include "LastingEffect.hpp"

LastingEffect::LastingEffect(std::string name, std::string description, int duration, bool isPhysical, bool isBuff) 
    : Effect(name, description, isPhysical, isBuff), duration(duration), remainingDuration(duration) {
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