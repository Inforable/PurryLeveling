#ifndef _BERSERKER_HPP
#define _BERSERKER_HPP

#include "unit/character/Character.hpp"

class Berserker : public Character {
public:
  Berserker(const std::string& name);
  Berserker();
  Berserker(std::string name, int level, int exp, int mastery, SkillTree* skillTree, Equipment* equipped);

  float rageMultiplier; // Damage multiplier, naik selama pertarungan

  void attack(Unit* target) override;
  void useSkill(const std::string& skillName, Unit* target) override;
  void levelUp() override;
  void reset() override;
  void setSkillTree() override;
};

#endif