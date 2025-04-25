#ifndef _SKILL_HPP
#define _SKILL_HPP

#include <string>
#include <vector>
#include "effect/Effect.hpp"

class Unit; // forward declaration

class Skill {
protected:
  std::string name;
  int manaCost;
  int masteryCost;
  int baseDamage;
  float effectChance; // 0.0 to 1.0
  std::vector<Effect*> effects;

public:
  Skill(std::string name, int manaCost, int masteryCost, int baseDamage, float effectChance);
  virtual ~Skill();

  // Getters
  std::string getName() const;
  int getManaCost() const;
  int getMasteryCost() const;
  int getBaseDamage() const;
  float getEffectChance() const;
  std::vector<Effect*> getEffects() const;

  // Setters
  void addEffect(Effect* effect);

  // Virtual casting interface (wajib override)
  virtual void cast(Unit* caster, std::vector<Unit*> target) = 0;
  virtual void cast(Unit* caster, std::vector<Unit*> target, float extraInfo) = 0;
};

#endif