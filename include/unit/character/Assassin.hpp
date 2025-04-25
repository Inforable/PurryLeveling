#ifndef _ASSASSIN_HPP
#define _ASSASSIN_HPP

#include "unit/character/Character.hpp"

class Assassin : public Character {
public:
  Assassin(const std::string& name);
  int crit_chance; // level 1 = 25%, level 50 = 50%
  int crit_multiplier; // level 1 = 2x, level 50 = 6x

  void attack(Unit* target) override;
  void useSkill(const std::string& skillName, Unit* target) override;
  void levelUp() override;
  void setSkillTree() override;
};

#endif