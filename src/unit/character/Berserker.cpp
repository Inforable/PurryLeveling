#include "unit/character/Berserker.hpp"
#include <iostream>
#include <cstdlib> // for rand()

Berserker::Berserker(const std::string& name)
    : Character(name) {
    rageMultiplier = 1.0f;
    // initIdleFromSheet(
    //     "assets/images/unit/character/fighter/Soldier-Idle.png",
    //     100, 100, 6, 24, 24, 6.f, 125.f);
}

Berserker::Berserker() : Character() {
    rageMultiplier = 1.0f;
    // initIdleFromSheet(
    //     "assets/images/unit/character/fighter/Soldier-Idle.png",
    //     100, 100, 6, 24, 24, 6.f, 125.f);
}

Berserker::Berserker(std::string name, int level, int exp, int mastery, SkillTree* skillTree, Equipment* equipped)
    : Character(name, level, exp, mastery, skillTree, equipped) {
    rageMultiplier = 1.0f;

    float scale = Stats::getScale(level);
    int bonusSTR = static_cast<int>(60.0f * pow(scale, 1.5f)); // 0 → 60+

    baseStats.setBonusStats("STR", bonusSTR);

    // initIdleFromSheet(
    //     "assets/images/unit/character/fighter/Soldier-Idle.png",
    //     100, 100, 6, 24, 24, 6.f, 125.f);
}

void Berserker::attack(Unit* target) {
    int baseDamage = getEffectiveStats().getSTR();
    int damage = static_cast<int>(baseDamage * rageMultiplier);

    std::cout << name << " attacks with rage for " << damage << " damage!" << std::endl;
    target->onDamageTaken(this, damage);
    rageMultiplier += 0.1f; // build rage per action
}

void Berserker::useSkill(const std::string& skillName, std::vector<Unit*> target) {
    std::cout << name << " unleashes rage with skill: " << skillName << std::endl;
    //useSkill(skillName, target, rageMultiplier);
    rageMultiplier += 0.1f;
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
    rageMultiplier = 1.0f;
    while (!activeEffects.empty()) {
        activeEffects.pop();
    }
    fullHeal();
    fullRestore();
}

void Berserker::setSkillTree() {
    std::cout << name << "'s Berserker skill tree is initialized." << std::endl;
    // To be implemented
}