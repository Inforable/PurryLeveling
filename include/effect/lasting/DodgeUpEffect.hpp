#pragma once

#include "effect/LastingEffect.hpp"

class DodgeUpEffect : public LastingEffect {
private:
  float bonusDodge; //0-100 (%)

public:
  DodgeUpEffect(int duration, float bonusDodge);

  void apply(Unit* caster, Unit* target) override;
  void remove(Unit* target) override;
  std::shared_ptr<Effect> clone() const override;
};
