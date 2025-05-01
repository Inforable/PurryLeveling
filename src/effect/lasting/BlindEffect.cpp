#include "effect/lasting/BlindEffect.hpp"
#include "unit/Unit.hpp"
#include <cstdlib> // for rand()

BlindEffect::BlindEffect(std::string name, std::string description, int duration, int missChanceIncrease)
    : LastingEffect(name, description, EffectTag::BLIND, duration, false, false, false), missChanceIncrease(missChanceIncrease) {}


std::shared_ptr<Effect> BlindEffect::clone() const {
  return std::make_shared<BlindEffect>(*this);
}
bool BlindEffect::onTurnStart(Unit* target) {
  if (remainingDuration > 0) {
    remainingDuration--;
  }
  return true;
}

int BlindEffect::onDamageTaken(Unit* caster, Unit* target, int damage) {
  // Blind modifies the chance of caster missing their attack
  int roll = rand() % 100;
  if (roll < missChanceIncrease) {
      // Attack misses!
      return 0; // No damage applied
  }
  return damage;
}

float BlindEffect::modifyOutgoingMultiplier(Unit* caster, float baseMultiplier) const {
  return baseMultiplier * 1.2;
}