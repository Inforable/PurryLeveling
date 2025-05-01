#include "effect/lasting/TauntEffect.hpp"

TauntEffect::TauntEffect(std::string name, std::string description, int duration, bool isImmutable)
    : LastingEffect(name, description, EffectTag::TAUNT, duration, true, true, isImmutable) {}

TauntEffect::~TauntEffect() {}

std::shared_ptr<Effect> TauntEffect::clone() const {
  return std::make_shared<TauntEffect>(*this);
}