#include "unit/Unit.hpp"
#include <iostream>

Unit::Unit() : name("Unknown"), level(1), currentHP(100), currentMP(50) {
    baseStats = Stats();
    extraStats = Stats::zero();
}

Unit::Unit(std::string name, int level)
    : name(name), level(level), currentHP(100), currentMP(50) {
    baseStats = Stats(level);
    extraStats = Stats::zero();
}

Unit::Unit(std::string name, int level, const Stats& baseStats)
    : name(name), level(level), baseStats(baseStats), currentHP(100), currentMP(50) {}

Unit::~Unit() {}

std::string Unit::getName() const { return name; }
int Unit::getLevel() const { return level; }
int Unit::getCurrentHP() const { return currentHP; }
int Unit::getMaxHP() const { return getEffectiveStats().getHPM(); }
int Unit::getCurrentMana() const { return currentMP; }
int Unit::getMaxMana() const { return getEffectiveStats().getMPM(); }

void Unit::setCurrentHP(int hp) { currentHP = hp; }
void Unit::setCurrentMP(int mp) { currentMP = mp; }
void Unit::setLevel(int lvl) { level = lvl; }
void Unit::setName(const std::string& n) { name = n; }

void Unit::fullHeal() { currentHP = getMaxHP(); }
void Unit::fullRestore() { currentMP = getMaxMana(); }

void Unit::clampHP() {
    if (currentHP > getMaxHP()) currentHP = getMaxHP();
    if (currentHP < 0) currentHP = 0;
}

void Unit::clampMP() {
    if (currentMP > getMaxMana()) currentMP = getMaxMana();
    if (currentMP < 0) currentMP = 0;
}

bool Unit::isDead() const { return currentHP <= 0; }

Stats Unit::getBaseStats() const { return baseStats; }
Stats Unit::getExtraStats() const { return extraStats; }

Stats Unit::getEffectiveStats() const {
    return baseStats + extraStats;
}

void Unit::takeDamage(int amount) {
    float dodgeChance = getEffectiveStats().getDGC();       

    float roll = static_cast<float>(rand()) / RAND_MAX;
    if (roll < dodgeChance) {
        std::cout << name << " dodged the attack!" << std::endl;
        return;
    }
    
    std::cout << name << " is hit!" << std::endl;
    currentHP -= amount;
    clampHP();
}

void Unit::heal(int amount) {
    currentHP += amount;
    clampHP();
}

void Unit::restoreMana(int amount) {
    currentMP += amount;
    clampMP();
}

void Unit::addEffect(Effect* effect) {
    activeEffects.push_back(effect);
    effect->apply(this);
}

void Unit::removeEffect(const std::string& effectName) {
    for (auto it = activeEffects.begin(); it != activeEffects.end(); ++it) {
        if ((*it)->getName() == effectName) {
            activeEffects.erase(it);
            break;
        }
    }
}


void Unit::useSkill(const std::string& skillName, std::vector<Unit*> target){
    for (auto it = skillList.begin(); it != skillList.end(); ++it) {
        if ((*it)->getName() == skillName) {
            (*it)->cast(this, target);
            break;
        }
    }
}

void Unit::addSkill(Skill* skill) {
    skillList.push_back(skill);
}

void Unit::removeSkill(const std::string& skillName) {
    for (auto it = skillList.begin(); it != skillList.end(); ++it) {
        if ((*it)->getName() == skillName) {
            (*it)->remove(this);
            skillList.erase(it);
            break;
        }
    }
}

void Unit::resetTurnCount() {
    this->turnCount = 0;
}

void Unit::advanceTurnCount(int add) {
    this->turnCount += add;
}

void Unit::onTurnStart() {
    for (auto it = activeEffects.begin(); it != activeEffects.end(); ++it) {
        if ((*it)->onTurnStart(this));
            bool skipTurn = true;
    }
    if (!skipTurn) {
        cout << "I am doing my turn!" << endl;
    }
    onTurnEnd();
}

int Unit::onDamageTaken(Unit* caster, int damage) {
    for (auto it = activeEffects.begin(); it != activeEffects.end(); ++it) {
        damage = (*it)->onDamageTaken(caster, this, damage);
    }
    takeDamage(damage);
    return damage;
}
void Unit::onTurnEnd() {
    for (auto it = activeEffects.begin(); it != activeEffects.end(); ++it) {
        (*it)->onTurnEnd(this);
    }
}

void Unit::onEffectTaken(Unit* target, Effect* effect) {
    for (auto it = activeEffects.begin(); it != activeEffects.end(); ++it) {
        if ((*it)->onEffectTaken(target, effect)) {
            return true;
        }
    }
    return false;
}

void Unit::initIdleFromSheet(const std::string& sheetPath,
                             int frameW, int frameH, int count,
                             int subW, int subH,
                             float fps, float displaySize) {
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
                             float displaySize) {
    idleAnim.fps = fps;
    idleAnim.loadFromFiles(folder, baseName, count);
    float h = idleAnim.frames[0].getSize().y;
    idleAnim.setScale(displaySize / float(h));
}
