#include "effect/lasting/ProtectionEffect.hpp"

ProtectionEffect::ProtectionEffect(std::string name, std::string description, int duration, bool isImmutable, float multiplier) 
: LastingEffect(name, description, EffectTag::PROTECTION, duration, true, true, isImmutable), multiplier(multiplier){

}

ProtectionEffect::~ProtectionEffect() {
}

std::shared_ptr<Effect> ProtectionEffect::clone() const {
    return std::make_shared<ProtectionEffect>(*this);
}

int ProtectionEffect::onDamageTaken(Unit* caster, Unit* target, int damage, bool isPhysical) {
    return damage * (1-multiplier);
}
