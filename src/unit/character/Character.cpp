#include "unit/character/Character.hpp"
#include <iostream>

using namespace std;

// Static members definition
int Character::gold = 0;

Character::Character() : Unit(), exp(0), mastery(0)
{
    this->tag = Tag::PLAYER;
}

Character::Character(string name)
    : Unit(name, 1), exp(0), mastery(0)
{
    this->tag = Tag::PLAYER;
}

Character::Character(std::string name, int level, int exp, int mastery, SkillTree* skillTree, Inventory* inventory)
    : Unit(name, level), exp(exp), mastery(mastery), inventory(inventory) {//skillTree(skillTree), equipped(equipped){
        this->tag = Tag::PLAYER;
        this->skillList = skillTree->GetAvailableSkills(*this);
    }
    
Character::Character(std::string name, int level, int exp, int mastery, SkillTree *skillTree)
    : Unit(name, level), exp(exp), mastery(mastery), skillTree(skillTree)
{
    this->tag = Tag::PLAYER;
    this->skillList = skillTree->GetAvailableSkills();
}

Character::~Character()
{
    // if (skillTree) {
    //     delete skillTree;
    //     skillTree = nullptr;
    // }
    // if (backpack) {
    //     delete backpack;
    //     backpack = nullptr;
    // }
    // if (equipped) {
    //     delete equipped;
    //     equipped = nullptr;
    // }
}

int Character::getExp() const { return exp; }
int Character::getMastery() const { return mastery; }
SkillTree* Character::getSkillTree() const {return skillTree;}

void Character::addExp(int amount)
{
    exp += amount;
}

void Character::gainMastery(int amount)
{
    mastery += amount;
}

void Character::useMastery(int amount) {
    mastery -= amount;
}

int Character::getGold() {
    return gold;
}

void Character::addGold(int amount)
{
    gold += amount;
}

void Character::spendGold(int amount)
{
    if (gold >= amount)
    {
        gold -= amount;
    }
    else
    {
        cout << "Not enough gold!\n";
    }
}

<<<<<<< HEAD
Inventory* Character::getInventory() {
    return inventory;
}

// Equipment* Character::getEquipment() const {
//     return nullptr;//equipped;
// }
=======
Inventory *Character::getInventory()
{
    return backpack;
}

void Character::attack(Unit *target)
{
    int x = target->onDamageTaken(this, getEffectiveStats().getSTR(), true);
}
>>>>>>> 84fc3c678a171d97e95fee221bcba5403e55439b

void Character::reset()
{
    fullHeal();
    fullRestore();
    for (auto &[name, effect] : activeEffects)
    {
        effect->remove(this);
    }
    activeEffects.clear();
    skillList.clear();
}

void Character::levelUp()
{
    exp -= level * 400;
    level++;
    float scale = Stats::getScale(level);
    float scale2 = scale * scale;

    baseStats.setSPD(21 + static_cast<int>(25 * scale));
    baseStats.setSTR(105 + static_cast<int>(1400 * scale));
    baseStats.setINT(105 + static_cast<int>(1400 * scale));
    baseStats.setHPM(315 + static_cast<int>(11700 * scale));
    baseStats.setMPM(315 + static_cast<int>(11700 * scale));
    baseStats.setARM(static_cast<int>(40 * scale));
    baseStats.setWRD(static_cast<int>(40 * scale));
    baseStats.setHPR(static_cast<int>(21.0f + static_cast<float>(480 * scale2)));
    baseStats.setMPR(static_cast<int>(14.0f + static_cast<float>(486 * scale2)));
    baseStats.setDGC((2.0f + 8.0f * scale) / 100.0f); // convert to 0.0–1.0
}

void Character::tryLevelUp()
{
    while (exp >= level * 400)
    {
        levelUp();
        std::cout << name << " leveled up to " << level << "!" << std::endl;
    }
}

bool Character::useSkill(const std::string &skillName, std::vector<Unit *> targets)
{
    return Unit::useSkill(skillName, targets);
}

int Character::onDamageTaken(Unit *caster, int damage, bool isPhysical)
{
    // damage = equipped->getWeapon()->onDamageTaken(caster, this, damage);
    // damage = equipped->getArmorBody()->onDamageTaken(caster, this, damage);
    // damage = equipped->getArmorHead()->onDamageTaken(caster, this, damage);
    // damage = equipped->getArmorFoot()->onDamageTaken(caster, this, damage);
    // damage = equipped->getPendant()->onDamageTaken(caster, this, damage);
    return this->Unit::onDamageTaken(caster, damage, isPhysical);
}

bool Character::onEffectTaken(Unit *target, std::shared_ptr<Effect> effect)
{
    // bool isTaken = equipped->getWeapon()->onEffectTaken(target, this, effect);
    // isTaken = equipped->getArmorBody()->onEffectTaken(target, this, effect);
    // isTaken = equipped->getArmorHead()->onEffectTaken(target, this, effect);
    // isTaken = equipped->getArmorFoot()->onEffectTaken(target, this, effect);
    // isTaken = equipped->getPendant()->onEffectTaken(target, this, effect);
    bool isTaken = Unit::onEffectTaken(target, effect);
    return isTaken;
}

void Character::onTurnEnd()
{
    // equipped->getWeapon()->onTurnEnd(this);
    // equipped->getArmorBody()->onTurnEnd(this);
    // equipped->getArmorHead()->onTurnEnd(this);
    // equipped->getArmorFoot()->onTurnEnd(this);
    // equipped->getPendant()->onTurnEnd(this);
    Unit::onTurnEnd();
}

bool Character::onTurnStart()
{
    // equipped->getWeapon()->onTurnStart(this);
    // equipped->getArmorBody()->onTurnStart(this);
    // equipped->getArmorHead()->onTurnStart(this);
    // equipped->getArmorFoot()->onTurnStart(this);
    // equipped->getPendant()->onTurnStart(this);
    bool takeTurn = Unit::onTurnStart();
    return takeTurn;
}