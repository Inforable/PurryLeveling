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
    Animation idleAnim;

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

    // call once after ctor, to load its idle frames
    void initIdleFromSheet(const std::string &sheet, int frameW, int frameH, int count, int subW, int subH, float fps, float displaySize);
    // per‐frame update + draw

    // Idle animation control
    void setIdlePosition(float x, float y)
    {
        idleAnim.setPosition(x, y);
    }
    void setIdleScale(float s) { idleAnim.setScale(s); }
    void updateIdle(float dt) { idleAnim.update(dt); }
    void drawIdle(sf::RenderWindow &w) { idleAnim.draw(w); }
};

#endif