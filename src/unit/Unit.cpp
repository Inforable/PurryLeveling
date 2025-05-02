#include "unit/Unit.hpp"
#include "effect/Effect.hpp"
#include "battle/BattleManager.hpp"
#include "util/RandomHelper.hpp"
#include <iostream>
#include <exception>

Unit::Unit() : name("Unknown"), level(1)
{
    baseStats = Stats();
    currentHP = baseStats.getHPM();
    currentMP = baseStats.getMPM();
    extraStats = Stats::zero();
}

Unit::Unit(std::string name, int level)
    : name(name), level(level)
{
    baseStats = Stats(level);
    currentHP = baseStats.getHPM();
    currentMP = baseStats.getMPM();
    extraStats = Stats::zero();
}

Unit::Unit(std::string name, int level, Tag tag)
    : name(name), level(level), tag(tag)
{

    baseStats = Stats(level);
    currentHP = baseStats.getHPM();
    currentMP = baseStats.getMPM();
    extraStats = Stats::zero();
}

Unit::Unit(std::string name, int level, const Stats &baseStats)
    : name(name), level(level), baseStats(baseStats), currentHP(100), currentMP(50) {}

Unit::~Unit()
{
    // // Delete all skills
    // for (std::shared_ptr<Skill> skill : skillList) {
    //     delete skill;
    // }
    // skillList.clear();

    // // Delete all active effects
    // while (!activeEffects.empty()) {
    //     std::shared_ptr<LastingEffect>ared_ptr<Effect> effect = activeEffects.top();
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
std::map<std::string, std::shared_ptr<LastingEffect>> Unit::getActiveEffects() const { return activeEffects; }

std::vector<std::shared_ptr<LastingEffect>> Unit::getEffects() const
{
    std::vector<std::shared_ptr<LastingEffect>> result;
    for (const auto &pair : activeEffects)
    {
        result.push_back(pair.second);
    }
    return result;
}

std::vector<std::shared_ptr<Skill>> Unit::getSkills() const
{
    return skillList;
}

void Unit::setCurrentHP(int hp)
{
    currentHP = hp;
    if (isDead())
    {
        if (battleManager)
        {
            battleManager->notifyUnitDead(this);
        }
    }
    clampHP();
}
void Unit::setCurrentMP(int mp) { 
    currentMP = mp;
    clampMP(); 
}
void Unit::setLevel(int lvl) { level = lvl; }
void Unit::setName(const std::string &n) { name = n; }
void Unit::setTag(const Tag& kind) { this->tag = kind; }
void Unit::setTargetable(bool targetable) { targetable = targetable; }

void Unit::fullHeal() { currentHP = getMaxHP(); }
void Unit::fullRestore() { currentMP = getMaxMana(); }

void Unit::clampHP()
{
    if (currentHP > getMaxHP())
        currentHP = getMaxHP();
    if (currentHP < 0)
        currentHP = 0;
}

void Unit::clampMP()
{
    if (currentMP > getMaxMana())
        currentMP = getMaxMana();
    if (currentMP < 0)
        currentMP = 0;
}

bool Unit::isDead() const { return currentHP <= 0; }

Stats Unit::getBaseStats() const { return baseStats; }
Stats Unit::getExtraStats() const { return extraStats; }

Stats Unit::getEffectiveStats() const
{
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

void Unit::heal(int amount)
{
    currentHP += amount;
    clampHP();
}

void Unit::restoreMana(int amount)
{
    currentMP += amount;
    clampMP();
}

void Unit::addEffect(std::shared_ptr<LastingEffect> effect)
{
    const std::string &name = effect->getName();
    auto it = activeEffects.find(name);
    if (it != activeEffects.end())
    {
        // delete it->second; // Prevent memory leak
        it->second->remove(this);
        activeEffects.erase(it);
    }
    activeEffects[name] = effect;
    std::cout << getName() << std::endl;
    std::cout << effect->getName();
    if (battleManager != nullptr) battleManager->notifyEffectApplied(this, effect);
}

void Unit::removeEffect(const std::string &name)
{
    auto it = activeEffects.find(name);
    if (it != activeEffects.end())
    {
        it = activeEffects.erase(it);
    }
    else
    {
        std::cout << "ga nemu boss: " << name << std::endl;
    }
}




bool Unit::useSkill(const std::string& skillName, std::vector<Unit*> targets) {
    for (std::shared_ptr<Skill> skill : skillList) {
        if (skill->getName() == skillName) {
            if (getCurrentMana() < skill->getManaCost()) {
                std::cout << "Not enough mana to cast " << name << "!\n";
                return false;
            }
            //std::cout << "masuk" << std::endl;
            float dmgMult = computeMultiplier(skill);
            // std::cout << "masuk2" << std::endl;
            if (dmgMult <= 0) {
                // std::cout << "masuk3" << std::endl;
                skill->cast(this, targets, 0);
                // std::cout << "masuk4" << std::endl;
                if (battleManager) {
                    this->battleManager->notifySkillUsed(skillName, this, targets[0]);
                }
                // std::cout << "masuk5" << std::endl;
            }          
            else {
            // std::cout << "masuk6" << std::endl;
            skill->cast(this, targets, dmgMult);
            // std::cout << "masuk7" << std::endl;
            }
            break;
        }
    }
    return true;
}

float Unit::computeMultiplier(std::shared_ptr<Skill> skill) {
    if (skill->getSkillType() != SkillType::DAMAGE_SKILL) return 0.0f;

    float multiplier = 1.0f;

    for (auto& [key, eff] : activeEffects) {
        multiplier += eff->modifyOutgoingMultiplier(this, multiplier);
    }
    
    return multiplier;
}

void Unit::addSkill(std::shared_ptr<Skill> skill)
{
    skillList.push_back(skill);
}

void Unit::removeSkill(const std::string &skillName)
{
    for (auto it = skillList.begin(); it != skillList.end(); ++it)
    {
        if ((*it)->getName() == skillName)
        {
            //(*it)->remove(this);
            skillList.erase(it);
            break;
        }
    }
}

int Unit::getTurnCount() const
{
    return turnCount;
}
void Unit::resetTurnCount()
{
    this->turnCount = 0;
}

void Unit::advanceTurnCount(int add) {
    this->turnCount += add;
}

void Unit::setTurnCount(int val) {
    this->turnCount = val;
    if (turnCount < 0) turnCount = 0;
    if (turnCount > 100) turnCount = 100;
}

bool Unit::onTurnStart() {
    for (auto it = activeEffects.begin(); it != activeEffects.end(); ) {
        if (it->second->isExpired()) {
            it->second->remove(this);
            if (battleManager) battleManager->notifyEffectExpired(this, it->second);
            it = activeEffects.erase(it); // erase dan lanjutkan iterasi
        }
        else
        {
            ++it;
        }
    }
    std::cout << this->getEffectiveStats().getSTR() << std::endl;

    bool takeTurn = true;
    for (auto &[name, effect] : activeEffects)
    {
        if (!effect->onTurnStart(this))
        {
            takeTurn = false;
        }
    }
    return takeTurn;
}

void Unit::onTurnEnd()
{
    for (auto &[name, eff] : activeEffects)
    {
        eff->onTurnEnd(this);
    }
    battleManager->notifyTurnEnd(this);
}



bool Unit::onEffectTaken(Unit *caster, std::shared_ptr<Effect> effect)
{
    // std::cout <<"masuk11" <<std::endl;
    for (auto &[name, eff] : activeEffects)
    {
        // std::cout <<"masuk12" <<std::endl;
        if (!eff->isExpired())
        {
            if (!eff->onEffectTaken(this, effect))
            {
                return false;
            }
        }
    }
    return true;
}

int Unit::dodgeAttempt(int damage) {
    if (RandomUtil::getFloat(0,100) < getEffectiveStats().getDGC()) return 0;
    return damage;
}

int Unit::onDamageTaken(Unit* caster, int damage, bool isPhysical) {
    //dodge roll
    damage = dodgeAttempt(damage);

    // std::cout << "DEBUG effect count " << activeEffects.size() << std::endl;
    for (auto &[name, eff] : activeEffects)
    {
        // std::cout << eff->getName() << eff->getRemainingDuration() << std::endl;
        // std::cout << "DEBUG BEFORE " << damage << std::endl;
        std::cout << "DAMAGE: " << damage << std::endl;
        damage = eff->onDamageTaken(caster, this, damage, isPhysical);
        // std::cout << "DEBUG AFTER " << damage << std::endl;
    }
    setCurrentHP(currentHP - damage);
    battleManager->notifyDamageDealt(damage, this);
    return damage;
}

int Unit::onDamageGiven(Unit* caster, int damage, bool isPhysical) {
    for (auto& [name, eff] : activeEffects) {
        damage = eff->onDamageTaken(caster, this, damage, isPhysical);
    }
    return damage;
}

int Unit::onHealTaken(Unit* caster, int healAmount) {
    std::cout << "HEALER??? " << this->getName() << std::endl;
    // std::cout << "DEBUG effect count " << activeEffects.size() << std::endl;
    for (auto& [name, eff] : activeEffects) {
        // std::cout << eff->getName() << eff->getRemainingDuration() << std::endl;
        // std::cout << "DEBUG BEFORE " << damagFe << std::endl;
        healAmount = eff->onHealTaken(caster, this, healAmount);
        // std::cout << "DEBUG AFTER " << damage << std::endl;
    }
    setCurrentHP(currentHP + healAmount);
    battleManager->notifyHeal(this, healAmount);
    return healAmount;
}

void Unit::onSuccessfulSkillHit(Unit* target) {
    for (auto& [name, eff] : activeEffects) {
        eff->onSuccessfulSkillHit(this, target);
    }
}

BattleManager* Unit::getBattleManager() { return battleManager; }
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
    for (auto it = activeEffects.begin(); it != activeEffects.end();)
    {
        if (it->second->isExpired())
        {
            it->second->remove(this);
            if (battleManager) battleManager->notifyEffectExpired(this, it->second);
            it = activeEffects.erase(it); // erase dan lanjutkan iterasi
        }
        else
        {
            ++it;
        }
    }
}

void Unit::setBattleManager(BattleManager *battleManager)
{
    this->battleManager = battleManager;
}

std::vector<Unit *> Unit::getPlayerUnits() const
{
    if (battleManager)
    {
        return battleManager->getPlayerUnits();
    }
    else
    {
        return {};
    }
}

std::vector<Unit *> Unit::getMobUnits() const
{
    if (battleManager)
    {
        return battleManager->getMobUnits();
    }
    else
    {
        return {};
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
    idleAnim.setOrigScale(scale);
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

void Unit::setIdleOrigin(float ox, float oy)
{
    idleAnim.sprite.setOrigin(ox, oy);
}

// void Unit::onDisperseEffect(bool isPurify) {
//     auto copyQueue = activeEffects;
//     while (!copyQueue.empty()) {
//         auto eff = copyQueue.top();
//         copyQueue.pop();
//         eff->onEffectDispersed(this, isPurify);
//     }
// }
