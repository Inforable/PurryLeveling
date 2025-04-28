#include "effect/lasting/VulnerableEffect.hpp"

VulnerableEffect::VulnerableEffect(std::string name, std::string description, int duration, bool isPhysical, bool isBuff, bool isImmutable, float multiplier) 
: LastingEffect(name, description, EffectTag::VULNERABLE, duration, isPhysical, isBuff, isImmutable), multiplier(multiplier);
{

}

VulnerableEffect::~VulnerableEffect() {
}

int VulnerableEffect::onDamageTaken(Unit* caster, Unit* target, int damage) {
    return damage * (1+multiplier);
}
