#ifndef _ASSASSIN_HPP
#define _ASSASSIN_HPP

#include "unit/character/Character.hpp"

class Assassin : public Character
{
private:
    float crit_chance;     // level 1 = 1%, level 50 = 50%
    float crit_multiplier; // level 1 = 1x, level 50 = 4x

public:
    Assassin(const std::string &name);
    Assassin();
    Assassin(std::string name, int level, int exp, int mastery, SkillTree *skillTree, Inventory *equipped);
    Assassin(std::string name, int level, int exp, int mastery, SkillTree *skillTree = nullptr);

    void attack(Unit *target) override;
    bool useSkill(const std::string &skillName, std::vector<Unit *> target) override;
    void levelUp() override;
    void setSkillTree() override;

    float getCritChance() const;
    void setCritChance(float chance);

    float getCritMult() const;
    void setCritMult(float mult);

    float computeMultiplier(std::shared_ptr<Skill> skill) override;
    void applyPassiveSkillEffect(const std::string &name);

    std::string getClassName() const override;
};

#endif