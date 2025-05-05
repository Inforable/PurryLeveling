#ifndef _BERSERKER_HPP
#define _BERSERKER_HPP

#include "unit/character/Character.hpp"

class Berserker : public Character {
private:
  float rageMultiplier; // Damage multiplier, naik selama pertarungan
  int rageStack = 0;
  int maxStack;
  int ragePerAction = 1;
  bool agitatoTriggered = false;

public:
  Berserker(const std::string& name);
  Berserker(std::string name, int level, int exp, int mastery, SkillTree* skillTree);
  Berserker();
  Berserker(std::string name, int level, int exp, int mastery, SkillTree* skillTree, Inventory* equipped);

  void attack(Unit* target) override;
  bool useSkill(const std::string& skillName, std::vector<Unit*> target) override;
  void levelUp() override;
  void reset() override;
  void setSkillTree() override;

  float computeMultiplier(std::shared_ptr<Skill> skill) override;
  void applyPassiveSkillEffect(std::string name);

  std::string getClassName() const override;
};

#endif