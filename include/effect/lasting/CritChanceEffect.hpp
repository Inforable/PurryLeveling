#ifndef _CRIT_CHANCE_EFFECT_HPP
#define _CRIT_CHANCE_EFFECT_HPP

#include "effect/LastingEffect.hpp"

class CritChanceEffect : public LastingEffect {
private:
  int bonusCritPerStack; // Besarnya bonus per stack (ex: +6%)
  bool isStackable = false;

public:
  CritChanceEffect(std::string name, std::string description, 
  int duration, int bonusCrit, bool isStackable = false);
  std::shared_ptr<Effect> clone() const;
  void apply(Unit* caster, Unit* target) override;
  void remove(Unit* target) override;

  bool onTurnStart(Unit* target);
};

#endif