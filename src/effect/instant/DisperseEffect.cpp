#include "DisperseEffect.hpp"
#include "unit/Unit.hpp"

DisperseEffect::DisperseEffect(std::string name, std::string description, bool isPhysical, bool isPurify) : 
    Effect(name, description, EffectTag::DISPERSE, isPhysical), isPurify(isPurify) {
}

DisperseEffect::~DisperseEffect() {
}

void DisperseEffect::apply(Unit* caster, Unit* target) {
    // Apply the disperse effect to the target unit
    if (target->onEffectTaken(target, this)) {
        target->onDisperseEffect(isPurify)
    }
    return;
    // Disperse the target unit's effects
}