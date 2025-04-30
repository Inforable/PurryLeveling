#include "effect/instant/DisperseEffect.hpp"
#include "unit/Unit.hpp"

DisperseEffect::DisperseEffect(std::string name, std::string description, bool isPhysical, bool isBuff) : 
    Effect(name, description, EffectTag::DISPERSE, isPhysical, isBuff) {
}

DisperseEffect::~DisperseEffect() {
}

std::shared_ptr<Effect> DisperseEffect::clone() const {
    return std::make_shared<DisperseEffect>(*this);
}

void DisperseEffect::apply(Unit* caster, Unit* target) {
    // Apply the disperse effect to the target unit
    if (target->onEffectTaken(target, std::make_shared<DisperseEffect>(*this))) {
        target->onEffectDispersed(isBuff);
    }
    return;
    // Disperse the target unit's effects
}