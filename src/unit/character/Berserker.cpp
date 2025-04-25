#include "unit/character/Berserker.hpp"
#include <iostream>
#include <cstdlib> // for rand()

Berserker::Berserker(const std::string& name)
    : Character(name) {
    rageMultiplier = 1.0f;
    initIdleFromSheet(
        "assets/images/unit/character/fighter/Soldier-Idle.png",
        100, 100, 6, 24, 24, 6.f, 125.f);
}

Berserker::Berserker() : Character() {
    rageMultiplier = 1.0f;
    initIdleFromSheet(
        "assets/images/unit/character/fighter/Soldier-Idle.png",
        100, 100, 6, 24, 24, 6.f, 125.f);
}

Berserker::Berserker(std::string name, int level, int exp, int mastery, SkillTree* skillTree, Equipment* equipped)
    : Character(std::string name, int level, int exp, int mastery, SkillTree* skillTree, Equipment* equipped) {
    rageMultiplier = 1.0f;
    initIdleFromSheet(
        "assets/images/unit/character/fighter/Soldier-Idle.png",
        100, 100, 6, 24, 24, 6.f, 125.f);
}

void Berserker::attack(Unit* target) {
    int baseDamage = getEffectiveStats().getSTR();
    int damage = static_cast<int>(baseDamage * rageMultiplier);

    std::cout << name << " attacks with rage for " << damage << " damage!" << std::endl;
    target->takeDamage(damage);
    rageMultiplier += 0.1f; // build rage per action
}

void Berserker::useSkill(const std::string& skillName, Unit* target) {
    std::cout << name << " unleashes rage with skill: " << skillName << std::endl;
    useSkill(skillName, target, rageMultiplier);
    rageMultiplier += 0.1f;
}

void Berserker::levelUp() {
    level++;
    baseStats.setSTR(baseStats.getSTR() + 5);
    baseStats.setINT(baseStats.getINT() + 1);
    baseStats.setSPD(baseStats.getSPD() + 2);
    baseStats.setHPM(baseStats.getHPM() + 150);
    baseStats.setMPM(baseStats.getMPM() + 50);
}

void Berserker::reset() {
    rageMultiplier = 1.0f;
    activeEffects.clear();
    fullHeal();
    fullRestore();
}

void Berserker::setSkillTree() {
    std::cout << name << "'s Berserker skill tree is initialized." << std::endl;
    // To be implemented
}