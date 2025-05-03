// #ifndef _CHARACTER_HPP
// #define _CHARACTER_HPP

// #include "unit/Unit.hpp"
// #include "gui/Animation.hpp"
// #include "skill/Skill.hpp"
// #include "skill/SkillTree.hpp"
// #include "inventory/Inventory.hpp"
// #include "inventory/Equipment.hpp"
// #include <map>

// class Character : public Unit
// {
// protected:
//     int exp;
//     int mastery;
//     static int gold;

//     SkillTree *skillTree;
//     Inventory *backpack;
//     Equipment *equipped;

// public:
//     Character();
//     Character(std::string name);
//     Character(std::string name, int level, int exp, int mastery, SkillTree *skillTree, Equipment *equipped);
//     virtual ~Character();

//     int getExp() const;
//     void addExp(int amount);

//     virtual void levelUp();
//     void tryLevelUp();

//     int getMastery() const;

//     void gainMastery(int amount);

//     static int getGold();
//     static void addGold(int amount);
//     static void spendGold(int amount);

//     Inventory* getInventory();
//     Equipment* getEquipment() const;

//     virtual void setSkillTree() = 0;
//     void attack(Unit *target) override;
//     virtual void useSkill(const std::string& skillName, std::vector<Unit*> target, float extraInfo);
//     virtual void reset();
//     virtual int onDamageTaken(Unit* caster, int damage) override;
//     virtual bool onEffectTaken(Unit* caster, std::shared_ptr<Effect> effect) override;
//     virtual void onTurnStart() override;
//     virtual void onTurnEnd() override;
// };

// #endif