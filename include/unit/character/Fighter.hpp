#ifndef _FIGHTER_HPP
#define _FIGHTER_HPP

#include "unit/character/Character.hpp"

class Fighter : public Character {
  private:
    float blockChance; // Chance to reduce damage to 0 when hit
  public:
    Fighter(const std::string& name);
    Fighter();
    Fighter(std::string name, int level, int exp, int mastery, SkillTree* skillTree, Equipment* equipped);

    void takeDamage(int amount) override;
    void attack(Unit* target) override;
    void useSkill(const std::string& skillName, std::vector<Unit*> target) override;
    void levelUp() override;
    void setSkillTree() override;
};

#endif