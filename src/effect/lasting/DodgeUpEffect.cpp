#include "effect/lasting/DodgeUpEffect.hpp"
#include "unit/Unit.hpp"

DodgeUpEffect::DodgeUpEffect(int duration, float bonusDodge)
    : LastingEffect("Dodge Up", "Increases dodge chance temporarily", 
        EffectTag::DODGE, duration, false, true, false),
      bonusDodge(bonusDodge)
{}

void DodgeUpEffect::apply(Unit* caster, Unit* target) {
  target->getExtraStats().setDGC(target->getExtraStats().getDGC() + bonusDodge);
}

void DodgeUpEffect::remove(Unit* target) {
  target->getExtraStats().setDGC(target->getExtraStats().getDGC() - bonusDodge);
}

std::shared_ptr<Effect> DodgeUpEffect::clone() const {
  return std::make_shared<DodgeUpEffect>(*this);
}

