#include "effect/lasting/StunEffect.hpp"


StunEffect::StunEffect(std::string name, std::string description, 
    int duration, bool isPhysical, bool isBuff, bool isImmutable) : 
    LastingEffect(name, description, EffectTag::STUN, duration, isPhysical, isBuff, isImmutable)
{
}

StunEffect::~StunEffect() {
}

bool StunEffect::onTurnStart(Unit* target) {
    return false;
}
