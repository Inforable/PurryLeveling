#include "unit/Unit.hpp"
#include "effect/Effect.hpp"
#include "battle/BattleManager.hpp"
#include <iostream>

Unit::Unit() : name("Unknown"), level(1), currentHP(100), currentMP(50), activeEffects([](LastingEffect* a, LastingEffect* b) { return a->getPriority() > b->getPriority(); }) 
{
    baseStats = Stats();
    extraStats = Stats::zero();
}

Unit::Unit(std::string name, int level)
    : name(name), level(level), currentHP(100), currentMP(50),  activeEffects([](LastingEffect* a, LastingEffect* b) { return a->getPriority() > b->getPriority(); })
{
    baseStats = Stats(level);
    extraStats = Stats::zero();
}

Unit::Unit(std::string name, int level, Tag tag)
    : name(name), level(level), currentHP(100), currentMP(50), tag(tag),  activeEffects([](LastingEffect* a, LastingEffect* b) { return a->getPriority() > b->getPriority(); })
{
    baseStats = Stats(level);
    extraStats = Stats::zero();
}

Unit::Unit(std::string name, int level, const Stats& baseStats)
    : name(name), level(level), baseStats(baseStats), currentHP(100), currentMP(50), activeEffects([](LastingEffect* a, LastingEffect* b) { return a->getPriority() > b->getPriority(); }) {}


Unit::~Unit() {
    // // Delete all skills
    // for (Skill* skill : skillList) {
    //     delete skill;
    // }
    // skillList.clear();

    // // Delete all active effects
    // while (!activeEffects.empty()) {
    //     LastingEffect* effect = activeEffects.top();
    //     activeEffects.pop();
    //     delete effect;
    // }
}

std::string Unit::getName() const { return name; }
int Unit::getLevel() const { return level; }
int Unit::getCurrentHP() const { return currentHP; }
int Unit::getMaxHP() const { return getEffectiveStats().getHPM(); }
int Unit::getCurrentMana() const { return currentMP; }
int Unit::getMaxMana() const { return getEffectiveStats().getMPM(); }
Tag Unit::getTag() const { return tag; }
bool Unit::getTargetable() const { return targetable; }

std::vector<LastingEffect*> Unit::getEffects() const {
    std::vector<LastingEffect*> result;
    for (const auto& pair : activeEffects) {
        result.push_back(pair.second);
    }
    return result;
}


std::vector<Skill*> Unit::getSkills() const {
    return skillList;
}

void Unit::setCurrentHP(int hp) {
    currentHP = hp;
    if (isDead()) {
        if (battleManager) {
            battleManager->notifyUnitDead(this);
        }
    }
    clampHP();
}
void Unit::setCurrentMP(int mp) { currentMP = mp; }
void Unit::setLevel(int lvl) { level = lvl; }
void Unit::setName(const std::string& n) { name = n; }
void Unit::setTargetable(bool targetable) { targetable = targetable; }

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

// void Unit::takeDamage(int amount) {
//     // float dodgeChance = getEffectiveStats().getDGC();       

//     // float roll = static_cast<float>(rand()) / RAND_MAX;
//     // if (roll < dodgeChance) {
//     //     std::cout << name << " dodged the attack!" << std::endl;
//     //     return;
//     // }
    
//     std::cout << name << " is hit!" << std::endl;
//     currentHP -= amount;
//     clampHP();
//     std::cout << currentHP << std::endl;
// }

void Unit::heal(int amount) {
    currentHP += amount;
    clampHP();
}

void Unit::restoreMana(int amount) {
    currentMP += amount;
    clampMP();
}

void Unit::addEffect(LastingEffect* effect) {
    const std::string& name = effect->getName();
    auto it = activeEffects.find(name);
    if (it != activeEffects.end()) {
        delete it->second; // Prevent memory leak
        activeEffects.erase(it);
    }
    activeEffects[name] = effect;
}


void Unit::removeEffect(LastingEffect* effect) {
    if (!effect) return;

    auto it = activeEffects.find(effect->getName());
    if (it != activeEffects.end() && it->second == effect) {
        delete it->second;
        activeEffects.erase(it);
    }
}



void Unit::useSkill(const std::string& skillName, std::vector<Unit*> targets) {
    for (Skill* skill : skillList) {
        if (skill->getName() == skillName) {
            if (computeMultiplier(skill) <= 0) skill->cast(this, targets, 0);
            else {
            float dmgMult = computeMultiplier(skill);
            skill->cast(this, targets, dmgMult);
            }
            break;
        }
    }
}

float Unit::computeMultiplier(Skill* skill) {
    if (skill->getSkillType() != SkillType::DAMAGE_SKILL) return 0;
     return 1.0f; }

void Unit::addSkill(Skill* skill) {
    skillList.push_back(skill);
}

void Unit::removeSkill(const std::string& skillName) {
    for (auto it = skillList.begin(); it != skillList.end(); ++it) {
        if ((*it)->getName() == skillName) {
            //(*it)->remove(this);
            skillList.erase(it);
            break;
        }
    }
}

int Unit::getTurnCount() const {
    return turnCount;
}
void Unit::resetTurnCount() {
    this->turnCount = 0;
}

void Unit::advanceTurnCount(int add) {
    this->turnCount += add;
}

void Unit::onTurnStart() {
    bool takeTurn = true;
    for (auto& [name, effect] : activeEffects) {
        if (effect->onTurnStart(this)) {
            takeTurn = false;
        }
    }
    if (takeTurn) {
        std::cout << "I am doing my turn!" << std::endl;
    }
}


bool Unit::onEffectTaken(Unit* caster, Effect* effect) {
    for (auto& [name, eff] : activeEffects) {
        if (!eff->onEffectTaken(this, effect)) {
            return false;
        }
    }
    effect->apply(caster, this);
    return true;
}


bool Unit::onEffectTaken(Unit* caster, Effect* effect) {
    for (auto& [name, eff] : activeEffects) {
        if (!eff->onEffectTaken(this, effect)) {
            return false;
        }
    }
    effect->apply(caster, this);
    return true;
}


int Unit::onDamageTaken(Unit* caster, int damage) {
    for (auto& [name, eff] : activeEffects) {
        std::cout << eff->getName() << std::endl;
        damage = eff->onDamageTaken(caster, this, damage);
    }
    setCurrentHP(currentHP - damage);
    battleManager->notifyDamageDealt(damage, this);
    return damage;
}

// void Unit::initIdleFromSheet(const std::string& sheetPath,
//                              int frameW, int frameH, int count,
//                              int subW, int subH,
//                              float fps, float displaySize) {
//     sf::Texture tex;
//     tex.loadFromFile(sheetPath);
//     tex.setSmooth(false);
//     idleAnim.fps = fps;
//     idleAnim.loadFromSheet(tex, frameW, frameH, count, subW, subH);
//     float scale = displaySize / float(subH);
//     idleAnim.setScale(scale);
// }

// void Unit::initIdleFromFiles(const std::string& folder,
//                              const std::string& baseName,
//                              int count,
//                              float fps,
//                              float displaySize) {
//     idleAnim.fps = fps;
//     idleAnim.loadFromFiles(folder, baseName, count);
//     float h = idleAnim.frames[0].getSize().y;
//     idleAnim.setScale(displaySize / float(h));
// }

// void Unit::setIdleOrigin(float ox, float oy) {
//   idleAnim.sprite.setOrigin(ox, oy);
// }

void Unit::onEffectDispersed(bool isPurify) {
    for (auto& [name, effect] : activeEffects) {
        effect->onEffectDispersed(this, isPurify);
    }
}

void Unit::setBattleManager(BattleManager* battleManager) {
    this->battleManager = battleManager;
}

std::vector<Unit*> Unit::getPlayerUnits() const {
    if (battleManager) {
        return battleManager->getPlayerUnits();
    } else {
        return {};
    }
}


std::vector<Unit*> Unit::getMobUnits() const {
    if (battleManager) {
        return battleManager->getMobUnits();
    } else {
        return {};
    }
}
// void Unit::initIdleFromSheet(const std::string& sheetPath,
//                              int frameW, int frameH, int count,
//                              int subW, int subH,
//                              float fps, float displaySize) {
//     sf::Texture tex;
//     tex.loadFromFile(sheetPath);
//     tex.setSmooth(false);
//     idleAnim.fps = fps;
//     idleAnim.loadFromSheet(tex, frameW, frameH, count, subW, subH);
//     float scale = displaySize / float(subH);
//     idleAnim.setScale(scale);
// }

// void Unit::initIdleFromFiles(const std::string& folder,
//                              const std::string& baseName,
//                              int count,
//                              float fps,
//                              float displaySize) {
//     idleAnim.fps = fps;
//     idleAnim.loadFromFiles(folder, baseName, count);
//     float h = idleAnim.frames[0].getSize().y;
//     idleAnim.setScale(displaySize / float(h));
// }

// void Unit::setIdleOrigin(float ox, float oy) {
//     idleAnim.sprite.setOrigin(ox, oy);
// }

// void Unit::onDisperseEffect(bool isPurify) {
//     auto copyQueue = activeEffects;
//     while (!copyQueue.empty()) {
//         auto eff = copyQueue.top();
//         copyQueue.pop();
//         eff->onEffectDispersed(this, isPurify);
//     }
// }
