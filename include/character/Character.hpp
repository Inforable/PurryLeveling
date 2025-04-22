#ifndef _CHARACTER_HPP
#define _CHARACTER_HPP

#include "unit/Unit.hpp"
#include "gui/Animation.hpp"
#include "inventory/Inventory.hpp"
#include "inventory/Equipment.hpp"
#include <map>

class Character : public Unit
{
protected:
    int exp;
    int mastery;
    int gold;

    std::map<std::string, Skill *> skillTree;
    Inventory *backpack;
    Equipment *equipped;

public:
    Character(std::string name);
    virtual ~Character();

    int getExp() const;
    int getMastery() const;
    int getGold() const;

    void addExp(int amount);
    void addGold(int amount);
    void spendGold(int amount);
    void gainMastery(int amount);

    void unlockSkill(const std::string &skillName);

    Inventory *getInventory() const;
    Equipment *getEquipment() const;

    virtual void levelUp() = 0;
    // virtual void printStatus() const;
    void printStatus() const;

    void attack(Unit *target) override;
    void useSkill(Skill *skill, Unit *target) override;
    void reset() override;
    sf::Vector2f getIdlePosition() const { return idleAnim.getPosition(); }
};

#endif