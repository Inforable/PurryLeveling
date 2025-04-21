#include "character/Character.hpp"
#include <iostream>

using namespace std;

Character::Character(string name)
    : Unit(name, 1), exp(0), mastery(0), gold(0)
{
    backpack = new Inventory();
    equipped = new Equipment();
}

Character::~Character()
{
    delete backpack;
    delete equipped;
}

int Character::getExp() const
{
    return exp;
}

int Character::getMastery() const
{
    return mastery;
}

int Character::getGold() const
{
    return gold;
}

void Character::addExp(int amount)
{
    exp += amount;
}

void Character::addGold(int amount)
{
    gold += amount;
}

void Character::spendGold(int amount)
{
    if (gold >= amount)
        gold -= amount;
    else
        cout << name << " does not have enough gold!\n";
}

void Character::gainMastery(int amount)
{
    mastery += amount;
}

void Character::unlockSkill(const string &skillName)
{
    if (skillTree.find(skillName) != skillTree.end())
    {
        addSkill(skillTree[skillName]);
        spendGold(skillTree[skillName]->getMasteryCost());
    }
    else
    {
        cout << "Skill not found in skill tree.\n";
    }
}

Inventory *Character::getInventory() const
{
    return backpack;
}

Equipment *Character::getEquipment() const
{
    return equipped;
}

void Character::printStatus() const
{
    cout << "===== STATUS =====\n";
    cout << "Name     : " << name << "\n";
    cout << "Level    : " << level << "\n";
    cout << "HP       : " << currentHP << "/" << maxHP << "\n";
    cout << "Mana     : " << currentMana << "/" << maxMana << "\n";
    cout << "Gold     : " << gold << "\n";
    cout << "EXP      : " << exp << "\n";
    cout << "Mastery  : " << mastery << "\n";
    cout << "===================\n";
}

void Character::attack(Unit *target)
{
}

void Character::useSkill(Skill *skill, Unit *target)
{
}

void Character::reset()
{
}

void Character::initIdleFromSheet(
    const std::string &sheet,
    int frameW, int frameH, int count, int subW, int subH, float fps, float displaySize)
{
    sf::Texture tex;
    tex.loadFromFile(sheet);
    tex.setSmooth(false);
    idleAnim.fps = fps;
    idleAnim.loadFromSheet(tex, frameW, frameH, count, subW, subH);
    float scale = displaySize / float(subH);
    idleAnim.setScale(scale);
}