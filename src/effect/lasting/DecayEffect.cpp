#include "effect/lasting/DecayEffect.hpp"

DecayEffect::DecayEffect(std::string name, std::string description, int duration, bool isImmutable, float multiplier) 
: LastingEffect(name, description, EffectTag::DECAY, duration, false, false, isImmutable), multiplier(multiplier)
{
    
}

DecayEffect::~DecayEffect() {
}

int DecayEffect::onHealTaken(Unit* caster, Unit* target, int healAmount) {
    return healAmount * (1-multiplier);
}
