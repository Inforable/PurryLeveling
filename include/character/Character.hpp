#ifndef _CHARACTER_HPP
#define _CHARACTER_HPP

#include "unit/Unit.hpp"
#include "gui/Animation.hpp"
#include "skill/Skill.hpp"
#include "skill/SkillTree.hpp"
#include "inventory/Inventory.hpp"
#include "inventory/Equipment.hpp"
#include <map>

class Character : public Unit
{
protected:
    int exp;
    int mastery;
    static int gold;

    SkillTree skillTree;
    std::vector<Skill *> skillList;
    static Inventory *backpack;
    Equipment *equipped;

public:
    Character(std::string name);
    virtual ~Character();

    int getExp() const;
    int getMastery() const;

    void addExp(int amount);
    static int getGold();
    static void addGold(int amount);
    static void spendGold(int amount);
    void gainMastery(int amount);

    Inventory* getInventory() const;
    Equipment* getEquipment() const;

    void levelUp();

    virtual void setSkillTree();
    void attack(Unit *target) override;
    void useSkill(Unit *target);
    void reset() override;
};

#endif