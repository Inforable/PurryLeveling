#include "unit/character/Berserker.hpp"
#include <iostream>
#include <cstdlib> // for rand()

Berserker::Berserker(const std::string& name)
    : Character(name) {
    rageMultiplier = 0.0f;
    rageStack = 0;
    maxStack = 20;
    this->skillTree = new SkillTree("Berserker", *this);
    // initIdleFromSheet(
    //     "assets/images/unit/character/fighter/Soldier-Idle.png",
    //     100, 100, 6, 24, 24, 6.f, 125.f);
}

Berserker::Berserker() : Character() {
    rageMultiplier = 0.0f;
    rageStack = 0;
    maxStack = 20;
    this->skillTree = new SkillTree("Berserker", *this);
    // initIdleFromSheet(
    //     "assets/images/unit/character/fighter/Soldier-Idle.png",
    //     100, 100, 6, 24, 24, 6.f, 125.f);
}

Berserker::Berserker(std::string name, int level, int exp, int mastery, SkillTree* skillTree, Inventory* equipped)
    : Character(name, level, exp, mastery, skillTree, equipped) {
        for (const auto& skill : skillList) {
            if (skill->getSkillType() == SkillType::PASSIVE_SKILL) {
                applyPassiveSkillEffect(skill->getName());
            }
        } rageStack = 0;

        if (skillTree == nullptr) {
            this->skillTree = new SkillTree("Berserker", *this);
        }
    
        float scale = Stats::getScale(level);
        int bonusSTR = static_cast<int>(60.0f * pow(scale, 1.5f)); // 0 → 60+
    
        baseStats.setBonusStats("STR", bonusSTR);
    
        // initIdleFromSheet(
        //     "assets/images/unit/character/fighter/Soldier-Idle.png",
        //     100, 100, 6, 24, 24, 6on.f, 125.f);
    }

Berserker::Berserker(std::string name, int level, int exp, int mastery, SkillTree* skillTree)
    : Character(name, level, exp, mastery, skillTree) {
    for (const auto& skill : skillList) {
        if (skill->getSkillType() == SkillType::PASSIVE_SKILL) {
            applyPassiveSkillEffect(skill->getName());
        }
    } rageStack = 0;

    float scale = Stats::getScale(level);
    int bonusSTR = static_cast<int>(60.0f * pow(scale, 1.5f)); // 0 → 60+

    baseStats.setBonusStats("STR", bonusSTR);

    // initIdleFromSheet(
    //     "assets/images/unit/character/fighter/Soldier-Idle.png",
    //     100, 100, 6, 24, 24, 6on.f, 125.f);
}

void Berserker::applyPassiveSkillEffect(std::string name) {    
    if (name == "Crescendo") {
        rageMultiplier = 0.01f;
        maxStack = 20;
    }
    else if (name == "Crescendo II") {
        rageMultiplier = 0.05f;
        maxStack = 20;
    }
    else if (name == "Agitato") {
        rageMultiplier = 0.05f;
        maxStack = 30;
        agitatoTriggered = false;
    }
    else if (name == "Pianoforte") {
        rageMultiplier = 0.05f;
        maxStack = 30;
        ragePerAction = 2;
    }
}

void Berserker::attack(Unit* target) {
    int baseDamage = getEffectiveStats().getSTR();
    int damage = static_cast<int>(baseDamage * rageMultiplier);

    std::cout << name << " attacks with rage for " << damage << " damage!" << std::endl;
    target->onDamageTaken(this, damage, true);
    if (rageStack < maxStack) rageStack += ragePerAction;
}

bool Berserker::useSkill(const std::string& skillName, std::vector<Unit*> target) {
    std::cout << name << " unleashes rage with skill: " << skillName << std::endl;
    Unit::useSkill(skillName, target);

    if (skillName == "Crashout") {
        return true;
    }

    else if (skillName == "Bloodletting") {
        int hpLoss = static_cast<int>(getMaxHP() * 0.05f);
        setCurrentHP(getCurrentHP() - hpLoss);
        rageStack = std::min(rageStack + 10, maxStack);
        std::cout << name << " sacrifices HP and gains rage!\n";
        return true;
    }

    else if (skillName == "Presto") {
        if (rageStack >= 18 && getCurrentHP() < 0.3f * getMaxHP()) {
            for (auto& skill : skillList) {
                skill->setCooldown(0);
            }
        }
        return true;
    }
    
    
    else if (rageStack < maxStack)  {
        rageStack += ragePerAction;
        rageStack = std::min(rageStack, maxStack);
        return true;
    }
    return false;
}

void Berserker::levelUp() {
    // Hitung bonus STR lama dari level sebelumnya
    float scaleBefore = static_cast<float>(level) / 100.0f;
    int oldBonusSTR = static_cast<int>(60.0f * pow(scaleBefore, 1.5f));
    baseStats.setBonusStats("STR", (-1)*oldBonusSTR);

    // Naik level
    Character::levelUp();

    // Hitung bonus STR baru
    float scaleAfter = static_cast<float>(level) / 100.0f;
    int newBonusSTR = static_cast<int>(60.0f * pow(scaleAfter, 1.5f));
    baseStats.setSTR(baseStats.getSTR() + newBonusSTR);
}

void Berserker::reset() {
    rageStack = 0;
    Character::reset();
}

void Berserker::setSkillTree() {
    std::cout << name << "'s Berserker skill tree is initialized." << std::endl;
    // To be implemented
}

float Berserker::computeMultiplier(std::shared_ptr<Skill> skill) {
    if (skill->getSkillType() != SkillType::DAMAGE_SKILL) return 0.0f;

    std::string name = skill->getName();
    float baseMult = 1.0f + rageStack * rageMultiplier;
    float extMult = 0.0f;

    if (name == "Crashout") {
        extMult = 0.5 * rageStack;
    }
    else if (name == "Desperate Strike") {
        float missingRatio = 1.0f - static_cast<float>(getCurrentHP()) / getMaxHP();
        extMult = 0.3f * missingRatio * 100.0f; // 0.3 * %missingHP
    }    
    else if (name == "Great Strike") extMult = 1.0f;
    else if (name == "Great Strike II") extMult = 2.0f;
    else if (name == "Bash") extMult = 4.0f;

    return baseMult * extMult * Unit::computeMultiplier(skill); // fallback
}

std::string Berserker::getClassName() const {
    return "Berserker";
}