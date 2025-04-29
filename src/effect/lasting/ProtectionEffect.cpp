#include "effect/lasting/ProtectionEffect.hpp"

ProtectionEffect::ProtectionEffect(std::string name, std::string description, int duration, bool isImmutable, float multiplier) 
: LastingEffect(name, description, EffectTag::PROTECTION, duration, true, true, isImmutable), multiplier(multiplier){

}

ProtectionEffect::~ProtectionEffect() {
}

int ProtectionEffect::onDamageTaken(Unit* caster, Unit* target, int damage) {
    return damage * (1-multiplier);
}
