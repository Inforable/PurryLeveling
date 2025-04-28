#ifndef _BERSERKER_HPP
#define _BERSERKER_HPP

#include "unit/character/Character.hpp"

class Berserker : public Character {
private:
  float rageMultiplier; // Damage multiplier, naik selama pertarungan

public:
  Berserker(const std::string& name);
  Berserker();
  Berserker(std::string name, int level, int exp, int mastery, SkillTree* skillTree, Equipment* equipped);

  void attack(Unit* target) override;
  void useSkill(const std::string& skillName, std::vector<Unit*> target) override;
  void levelUp() override;
  void reset() override;
  void setSkillTree() override;
};

#endif