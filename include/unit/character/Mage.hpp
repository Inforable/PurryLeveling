#ifndef _MAGE_HPP
#define _MAGE_HPP

#include "unit/character/Character.hpp"
#include <vector>

class Mage : public Character {
private:
    float extraMana; // Extra mana gained every attack

public:
    Mage(const std::string& name);
    Mage(std::string name, int level, int exp, int mastery, SkillTree* skillTree);
    Mage();
    Mage(std::string name, int level, int exp, int mastery, SkillTree* skillTree, Inventory* equipped);

    void attack(Unit* target) override;
    bool useSkill(const std::string& skillName, std::vector<Unit*> target) override;
    void levelUp() override;
    void setSkillTree() override;
    //virtual float computeMultiplier(std::shared_ptr<Skill> skill) override;

    std::string getClassName() const override;
};

#endif