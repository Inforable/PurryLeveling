#include "effect/instant/DisperseEffect.hpp"
#include "unit/Unit.hpp"

DisperseEffect::DisperseEffect(std::string name, std::string description, bool isPhysical, bool isBuff, bool isPurify) : 
    Effect(name, description, EffectTag::DISPERSE, isPhysical, isBuff), isPurify(isPurify) {
}

DisperseEffect::~DisperseEffect() {
}

bool DisperseEffect::getIsPurify() const {
    return isPurify;
}

void DisperseEffect::apply(Unit* caster, Unit* target) {
    // Apply the disperse effect to the target unit
    if (target->onEffectTaken(target, this)) {
        target->onEffectDispersed(isPurify);
    }
    return;
    // Disperse the target unit's effects
}