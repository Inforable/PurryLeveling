#include "unit/character/Assassin.hpp"
#include <iostream>
#include <cstdlib> // for rand()

Assassin::Assassin(const std::string& name)
    : Character(name) {
    crit_chance = 0.01f;       // 1%
    crit_multiplier = 1.0f;    // 1x
    initIdleFromSheet(
        "assets/images/unit/character/assassin/Assassin-Idle.png",
        32, 32, 10, 32, 32, 8.f, 125.f);
}

Assassin::Assassin()
    : Character() {
    crit_chance = 0.01f;       // 1%
    crit_multiplier = 1.0f;    // 1x
    initIdleFromSheet(
        "assets/images/unit/character/assassin/Assassin-Idle.png",
        32, 32, 10, 32, 32, 8.f, 125.f);
}

Assassin::Assassin(std::string name, int level, int exp, int mastery, SkillTree *skillTree, Equipment *equipped)
    : Character(std::string name, int level, int exp, int mastery, SkillTree *skillTree, Equipment *equipped) {

    float scale = static_cast<float>(level) / 100.0f;

    crit_chance = (1.0f + 49.0f * scale) / 100.0f;
    crit_multiplier = 1.0f + 3.0f * scale;
    int extraSPD = static_cast<int>(20.0f * scale * scale); // 0 → 20

    baseStats.setSPD(baseStats.getSPD() + extraSPD);

    initIdleFromSheet(
        "assets/images/unit/character/assassin/Assassin-Idle.png",
        32, 32, 10, 32, 32, 8.f, 125.f);
}

void Assassin::attack(Unit* target) {
    int baseDamage = getEffectiveStats().getSTR();
    float roll = static_cast<float>(rand()) / RAND_MAX;
    int damage = baseDamage;

    if (roll < crit_chance) {
        damage = static_cast<int>(baseDamage * crit_multiplier);
        std::cout << name << " lands a critical hit!" << std::endl;
    }

    std::cout << name << " attacks " << target->getName()
              << " for " << damage << " damage!" << std::endl;
    target->takeDamage(damage);
}

void Assassin::useSkill(const std::string& skillName, std::vector<Unit*> target) {
    if (roll < crit_chance) {
        useSkill(skillName, target, crit_multiplier);
        std::cout << name << " lands a critical hit!" << std::endl;
        return;
    }
    Unit::useSkill(skillName, target);
}

void Assassin::levelUp() {
    // Hitung bonus SPD lama dari level sebelumnya
    float scaleBefore = static_cast<float>(level) / 100.0f;
    int oldBonusSPD = static_cast<int>(20.0f * scaleBefore * scaleBefore);
    baseStats.setSPD(baseStats.getSPD() - oldBonusSPD);

    // Naik level
    Character::levelUp();

    // Hitung bonus SPD baru
    float scaleAfter = static_cast<float>(level) / 100.0f;
    int newBonusSPD = static_cast<int>(20.0f * scaleAfter * scaleAfter);
    baseStats.setSPD(baseStats.getSPD() + newBonusSPD);

    // Update crit stats
    crit_chance = (1.0f + 49.0f * scaleAfter) / 100.0f;
    crit_multiplier = 1.0f + 3.0f * scaleAfter;
}

void Assassin::takeDamage(int amount) {
    float dodgeChance = getEffectiveStats().getDGC();       
    float agilityFactor = getEffectiveStats().getSPD() / 200.0f;
    float totalMissChance = dodgeChance + agilityFactor;

    float roll = static_cast<float>(rand()) / RAND_MAX;
    if (roll < totalMissChance) {
        std::cout << name << " dodged the attack!" << std::endl;
        return;
    }

    std::cout << name << " dodged the attack gracefully like a shadow!" << std::endl;
    currentHP -= amount;
    Unit::clampHP();
}

void Assassin::setSkillTree() {
    std::cout << name << "'s skill tree is initialized.\n";
    // Future implementation
}