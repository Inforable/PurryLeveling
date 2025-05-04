#include "effect/lasting/StrengthenEffect.hpp"
#include "unit/Unit.hpp"
#include <iostream>

StrengthenEffect::StrengthenEffect(std::string name, std::string description, int duration, bool isPhysical, bool isImmutable, float multiplier)
    : LastingEffect(name, description, EffectTag::STRENGTHEN, duration, isPhysical, true, isImmutable), multiplier(multiplier) {}

StrengthenEffect::~StrengthenEffect() {}

std::shared_ptr<Effect> StrengthenEffect::clone() const {
  return std::make_shared<StrengthenEffect>(*this);
}


void StrengthenEffect::apply(Unit* caster, Unit* target) {
  if (target->onEffectTaken(caster, std::make_shared<StrengthenEffect>(*this))) {
      std::cout << target->getEffectiveStats().getSTR() << std::endl;
      target->addEffect(std::make_shared<StrengthenEffect>(*this));
      target->modifyUnitSTR
      (
          target->getEffectiveStats().getSTR()*(1+multiplier)
      );
      
      target->modifyUnitINT
      (
          target->getEffectiveStats().getINT()*(1+multiplier)
      );
      std::cout << target->getEffectiveStats().getSTR() << std::endl;
  }
}

void StrengthenEffect::remove(Unit* target) {
  target->modifyUnitSTR
      (
          target->getEffectiveStats().getSTR()/(1+multiplier)
      );
      
  target->modifyUnitINT
      (
          target->getEffectiveStats().getINT()/(1+multiplier)
      );
}