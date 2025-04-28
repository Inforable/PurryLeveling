#ifndef _CRIT_CHANCE_EFFECT_HPP
#define _CRIT_CHANCE_EFFECT_HPP

#include "effect/LastingEffect.hpp"

class CritChanceEffect : public LastingEffect {
private:
  int bonusCritPerStack; // Besarnya bonus per stack (ex: +6%)
  bool isStackable = false;

public:
  CritChanceEffect(std::string name, std::string description, 
  int duration, bool isPhysical, bool isBuff, int bonusCrit, bool isImmutable, bool isStackable = false);

  void apply(Unit* caster, Unit* target) override;
  void remove(Unit* target) override;

  bool onTurnStart(Unit* target);
  void onTurnEnd(Unit* target) override;
  int onDamageTaken(Unit* caster, Unit* target, int damage) override;
  bool onEffectTaken(Unit* target, Effect* effect) override;
};

#endif