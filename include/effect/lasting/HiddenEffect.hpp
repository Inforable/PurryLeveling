#pragma once

#include "effect/LastingEffect.hpp"
#include <memory>

class HiddenEffect : public LastingEffect {
private:
  float manaDrainPercent;
  float bonusDamageMultiplier;
  bool expiredByAction;

public:
  HiddenEffect(int duration, float manaDrainPercent = 0.2f, float bonusDamageMultiplier = 1.2f);

  std::shared_ptr<Effect> clone() const override;
  bool onTurnStart(Unit* target) override;
  int onDamageTaken(Unit* caster, Unit* target, int damage, bool isPhysical) override;
  void onEffectDispersed(Unit* target, bool isPurify);
  std::string getTagName() const; // optional display
};