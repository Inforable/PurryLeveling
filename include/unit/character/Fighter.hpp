#ifndef _FIGHTER_HPP
#define _FIGHTER_HPP

#include "unit/character/Character.hpp"

class Fighter : public Character {
  private:
    float blockChance; // Chance to reduce damage to 0 when hit
    int blockStack = 0;
    bool passiveIVActive = false;

  public:
    Fighter(const std::string& name);
    Fighter(std::string name, int level, int exp, int mastery, SkillTree *skillTree);
    Fighter();
    Fighter(std::string name, int level, int exp, int mastery, SkillTree* skillTree, Inventory* equipped);
    void attack(Unit* target) override;
    bool useSkill(const std::string& skillName, std::vector<Unit*> target) override;
    void levelUp() override;
    void setSkillTree() override;
    bool onTurnStart() override;

    void applyPassiveSkillEffect(const std::string& name);
    int onDamageTaken(Unit* caster, int damage, bool isPhysical) override;
    float computeMultiplier(std::shared_ptr<Skill> skill) override;
    float getTotalBlockChance() const;

    std::string getClassName() const override;
};

#endif