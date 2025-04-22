#ifndef _SKILL_H
#define _SKILL_H

#include <string>
#include <vector>
#include "effect/Effect.hpp"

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

  std::string getName() const;
  int getManaCost() const;
  int getMasteryCost() const;
  int getBaseDamage() const;
  float getEffectChance() const;
  std::vector<Effect*> getEffects() const;
  std::vector<std::string> getChildSkillNames() const;

  void addEffect(Effect* effect);
};

#endif