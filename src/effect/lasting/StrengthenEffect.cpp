#include "effect/lasting/StrengthenEffect.hpp"
#include <iostream>

StrengthenEffect::StrengthenEffect(std::string name, std::string description, int duration, bool isPhysical, bool isImmutable, float multiplier)
    : LastingEffect(name, description, EffectTag::STRENGTHEN, duration, isPhysical, true, isImmutable), multiplier(multiplier) {}

StrengthenEffect::~StrengthenEffect() {}

std::shared_ptr<Effect> StrengthenEffect::clone() const {
  return std::make_shared<StrengthenEffect>(*this);
}

float StrengthenEffect::modifyOutgoingMultiplier(Unit* caster, float baseMultiplier) const {
  return baseMultiplier * multiplier;
}
