#include "effect/lasting/HiddenEffect.hpp"
#include "unit/Unit.hpp"

HiddenEffect::HiddenEffect(int duration, float manaDrainPercent, float bonusDamageMultiplier)
    : LastingEffect("Hidden", "Unit is untargetable and deals bonus damage", 
        EffectTag::HIDDEN, duration, false, true, false),
      manaDrainPercent(manaDrainPercent), bonusDamageMultiplier(bonusDamageMultiplier), expiredByAction(false)
{}

std::shared_ptr<Effect> HiddenEffect::clone() const {
  return std::make_shared<HiddenEffect>(*this);
}

bool HiddenEffect::onTurnStart(Unit* target) {
  int drain = static_cast<int>(target->getMaxMana() * manaDrainPercent);
  target->restoreMana(-drain);

  if (target->getCurrentMana() <= 0) {
    remainingDuration = 0;
  } else {
    decrementDuration();
  }
  return (isExpired() || expiredByAction);
}

int HiddenEffect::onDamageTaken(Unit* caster, Unit* target, int damage, bool isPhysical) {
  return damage;
}

void HiddenEffect::onEffectDispersed(Unit* target, bool isPurify) {
  if (isPurify) return;
  expiredByAction = true;
}

std::string HiddenEffect::getTagName() const {
  return "Hidden";
}
