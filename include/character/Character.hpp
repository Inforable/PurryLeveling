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
    static Inventory *backpack;
    Equipment *equipped;

public:
    Character();
    Character(std::string name);
    virtual ~Character();

    int getExp() const;
    void addExp(int amount);

    virtual void levelUp() = 0;

    int getMastery() const;

    void gainMastery(int amount);

    static int getGold();
    static void addGold(int amount);
    static void spendGold(int amount);

    static Inventory* getInventory() const;
    Equipment* getEquipment() const;

    virtual void setSkillTree() = 0;
    void attack(Unit *target) override;
    void useSkill(Unit *target);
    void reset() override;
};

#endif