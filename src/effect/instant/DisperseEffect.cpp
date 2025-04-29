#include "effect/instant/DisperseEffect.hpp"
#include "unit/Unit.hpp"

DisperseEffect::DisperseEffect(std::string name, std::string description, bool isPhysical, bool isBuff) : 
    Effect(name, description, EffectTag::DISPERSE, isPhysical, isBuff) {
}

DisperseEffect::~DisperseEffect() {
}

void DisperseEffect::apply(Unit* caster, Unit* target) {
    // Apply the disperse effect to the target unit
    if (target->onEffectTaken(target, std::make_shared<DisperseEffect>(*this))) {
        target->onEffectDispersed(isBuff);
    }
    return;
    // Disperse the target unit's effects
}