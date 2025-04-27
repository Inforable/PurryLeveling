#include "unit/Unit.hpp"
#include "effect/Effect.hpp"
#include <iostream>

using namespace std;

Unit::Unit(string name, int level)
    : name(name), level(level), currentHP(100), maxHP(100),
      currentMana(50), maxMana(50), healthRegen(5), manaRegen(5),
      attackDamage(10)
{
    stats = {{"str", 0}, {"agi", 0}, {"int", 0}, {"dex", 0}, {"vit", 0}, {"lck", 0}};
}

Unit::~Unit() {}

string Unit::getName() const
{
    return name;
}

int Unit::getLevel() const
{
    return level;
}

int Unit::getCurrentHP() const
{
    return currentHP;
}

int Unit::getMaxHP() const
{
    return maxHP;
}

int Unit::getCurrentMana() const
{
    return currentMana;
}

int Unit::getMaxMana() const
{
    return maxMana;
}

void Unit::takeDamage(int amount)
{
    currentHP -= amount;
    if (currentHP < 0)
        currentHP = 0;
    cout << name << " takes " << amount << " damage. (" << currentHP << "/" << maxHP << ")\n";
}

void Unit::heal(int amount)
{
    currentHP += amount;
    if (currentHP > maxHP)
        currentHP = maxHP;
    cout << name << " heals " << amount << " HP. (" << currentHP << "/" << maxHP << ")\n";
}

void Unit::restoreMana(int amount)
{
    currentMana += amount;
    if (currentMana > maxMana)
        currentMana = maxMana;
    cout << name << " restores " << amount << " Mana. (" << currentMana << "/" << maxMana << ")\n";
}

void Unit::addSkill(Skill *skill)
{
    skills.push_back(skill);
    cout << name << " learned skill: " << skill->getName() << "\n";
}

void Unit::removeSkill(const string &skillName)
{
    for (auto it = skills.begin(); it != skills.end(); ++it)
    {
        if ((*it)->getName() == skillName)
        {
            skills.erase(it);
            cout << name << " forgot skill: " << skillName << "\n";
            break;
        }
    }
}

void Unit::addEffect(Effect *effect)
{
    activeEffects.push_back(effect);
    effect->apply(this);
    cout << name << " gains effect: " << effect->getName() << "\n";
}

void Unit::removeEffect(const string &effectName)
{
    for (auto it = activeEffects.begin(); it != activeEffects.end(); ++it)
    {
        if ((*it)->getName() == effectName)
        {
            (*it)->remove(this);
            activeEffects.erase(it);
            cout << name << " loses effect: " << effectName << "\n";
            break;
        }
    }
}

void Unit::initIdleFromSheet(const std::string &sheetPath,
                             int frameW, int frameH, int count,
                             int subW, int subH,
                             float fps, float displaySize)
{
    sf::Texture tex;
    tex.loadFromFile(sheetPath);
    tex.setSmooth(false);
    idleAnim.fps = fps;
    idleAnim.loadFromSheet(tex, frameW, frameH, count, subW, subH);
    float scale = displaySize / float(subH);
    idleAnim.setScale(scale);
}

void Unit::initIdleFromFiles(const std::string &folder,
                             const std::string &baseName,
                             int count,
                             float fps,
                             float displaySize)
{
    idleAnim.fps = fps;
    idleAnim.loadFromFiles(folder, baseName, count);
    float h = idleAnim.frames[0].getSize().y;
    idleAnim.setScale(displaySize / float(h));
}

void Unit::setIdleOrigin(float ox, float oy) {
  idleAnim.sprite.setOrigin(ox, oy);
}