#include "unit/Unit.hpp"
#include <iostream>
#include <algorithm>

using namespace std;

Unit::Unit(std::string name, int level)
    : name(name), level(level)
{
    // Base Speed
    int speed = 20 + std::min(10, level) + 2 * std::max(0, level - 10);

    // Base STR & INT
    int str = speed * 5;
    int intel = str;

    // Base HP & MP
    int hp = speed * 15;
    int mp = hp;

    // Base DODGE = 2^((level / 10) + 1)
    int dodge = 1 << ((level / 10) + 1);

    // Base ARM & WRD
    int defense = std::max(0, level - 5);

    baseStats.setStat("SPD", speed);
    baseStats.setStat("STR", str);
    baseStats.setStat("INT", intel);
    baseStats.setStat("HPM", hp);
    baseStats.setStat("MPM", mp);
    baseStats.setStat("CR%", 5);
    baseStats.setStat("DG%", dodge);
    baseStats.setStat("ARM", defense);
    baseStats.setStat("WRD", defense);
    baseStats.setStat("HPR", 5);
    baseStats.setStat("MPR", 5);

    extraStats = Stats(); // kosong di awal
    currentHP = getMaxHP();
    currentMP = getMaxMana();
}

Unit::~Unit() {}

string Unit::getName() const { return name; }
int Unit::getLevel() const { return level; }

int Unit::getCurrentHP() const { return currentHP; }
int Unit::getCurrentMana() const { return currentMP; }

int Unit::getMaxHP() const {
    return std::max(1, getEffectiveStats().getStat("HPM"));
}

int Unit::getMaxMana() const {
    return std::max(0, getEffectiveStats().getStat("MPM"));
}

void Unit::setCurrentHP(int hp) {
    currentHP = hp;
    clampHP();
}

void Unit::setCurrentMP(int mp) {
    currentMP = mp;
    clampMP();
}

void Unit::setLevel(int lvl) {
    level = lvl;
}

void Unit::setName(const std::string& n) {
    name = n;
}

void Unit::fullHeal() {
    currentHP = getMaxHP();
}

void Unit::fullRestore() {
    currentMP = getMaxMana();
}

void Unit::clampHP() {
    currentHP = std::clamp(currentHP, 0, getMaxHP());
}

void Unit::clampMP() {
    currentMP = std::clamp(currentMP, 0, getMaxMana());
}

bool Unit::isDead() const {
    return currentHP <= 0;
}

void Unit::takeDamage(int amount) {
    currentHP -= amount;
    clampHP();
    cout << name << " takes " << amount << " damage. (" << currentHP << "/" << getMaxHP() << ")\n";
}

void Unit::heal(int amount) {
    currentHP += amount;
    clampHP();
    cout << name << " heals " << amount << " HP. (" << currentHP << "/" << getMaxHP() << ")\n";
}

void Unit::restoreMana(int amount) {
    currentMP += amount;
    clampMP();
    cout << name << " restores " << amount << " MP. (" << currentMP << "/" << getMaxMana() << ")\n";
}

void Unit::addEffect(Effect* effect) {
    activeEffects.push_back(effect);
    effect->apply(this);
    cout << name << " gains effect: " << effect->getName() << "\n";
}

void Unit::removeEffect(const std::string& effectName) {
    for (auto it = activeEffects.begin(); it != activeEffects.end(); ++it) {
        if ((*it)->getName() == effectName) {
            (*it)->remove(this);
            activeEffects.erase(it);
            cout << name << " loses effect: " << effectName << "\n";
            break;
        }
    }
}

Stats Unit::getEffectiveStats() const {
    return baseStats + extraStats;
}

void Unit::initIdleFromSheet(const std::string& sheetPath,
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

void Unit::initIdleFromFiles(const std::string& folder,
                             const std::string& baseName,
                             int count,
                             float fps,
                             float displaySize)
{
    idleAnim.fps = fps;
    idleAnim.loadFromFiles(folder, baseName, count);
    float h = idleAnim.frames[0].getSize().y;
    idleAnim.setScale(displaySize / float(h));
}