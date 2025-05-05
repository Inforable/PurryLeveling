#ifndef _CHARACTER_HPP
#define _CHARACTER_HPP

#include "unit/Unit.hpp"
#include "skill/skill/Skill.hpp"
#include "gui/Animation.hpp"
#include "skill/SkillTree.hpp"
#include "inventory/Inventory.hpp"
#include <map>

class Character : public Unit
{
protected:
    int exp;
    int mastery;
    static int gold;

    SkillTree *skillTree;
    Inventory *backpack;
    Animation idleAnim;

public:
    Character();
    Character(std::string name);
    Character(std::string name, int level, int exp, int mastery, SkillTree *skillTree, Inventory *inventory);
    Character(std::string name, int level, int exp, int mastery, SkillTree *skillTree);

    virtual ~Character();

    int getExp() const;
    void addExp(int amount);

    virtual void levelUp();
    void tryLevelUp();

    int getMastery() const;
    void gainMastery(int amount);
    void useMastery(int amount);
    SkillTree* getSkillTree() const;

    static int getGold();
    static void addGold(int amount);
    static void spendGold(int amount);

    Inventory *getInventory();
    void setInventory(Inventory* inv);

    virtual void setSkillTree() = 0;

    void attack(Unit *target) override;

    virtual int onDamageTaken(Unit *caster, int damage, bool isPhysical) override;
    virtual bool useSkill(const std::string &skillName, std::vector<Unit *> target);
    virtual bool onEffectTaken(Unit *caster, std::shared_ptr<Effect> effect) override;

    virtual bool onTurnStart() override;
    virtual void onTurnEnd() override;

    virtual void reset();
};

#endif