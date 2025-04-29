#include "unit/character/Fighter.hpp"
#include <iostream>
#include <cstdlib> // for rand()

Fighter::Fighter(const std::string& name)
    : Character(name) {
    blockChance = 0.1f; // 10% block by default
    // initIdleFromSheet(
    //     "assets/images/unit/character/fighter/Soldier-Idle.png",
    //     100, 100, 6, 24, 24, 6.f, 125.f);
}

Fighter::Fighter() : Character() {
    blockChance = 0.1f;
    // initIdleFromSheet(
    //     "assets/images/unit/character/fighter/Soldier-Idle.png",
    //     100, 100, 6, 24, 24, 6.f, 125.f);
}

Fighter::Fighter(std::string name, int level, int exp, int mastery, SkillTree* skillTree, Equipment* equipped)
    : Character(name, level, exp, mastery, skillTree, equipped) {

    float scale = Stats::getScale(level);

    blockChance = 0.1f + 0.2f * pow(scale, 1.2f);
    baseStats.setBonusStats("STR", static_cast<int>(45.0f * pow(scale, 1.4f)));
    
    // initIdleFromSheet(
    //     "assets/images/unit/character/fighter/Soldier-Idle.png",
    //     100, 100, 6, 24, 24, 6.f, 125.f);
}

void Fighter::attack(Unit* target) {
    int damage = getEffectiveStats().getSTR();
    std::cout << name << " punches " << target->getName()
              << " for " << damage << " damage!" << std::endl;
    target->onDamageTaken(this, damage);
}

// void Fighter::takeDamage(int amount) {
//     float roll = static_cast<float>(rand()) / RAND_MAX;
//     if (roll < blockChance) {
//         std::cout << name << " blocked the attack!" << std::endl;
//         return;
//     }

//     std::cout << name << " was hit for " << amount << " damage!" << std::endl;
//     currentHP -= amount;
//     clampHP();
// }

void Fighter::useSkill(const std::string& skillName, std::vector<Unit*> target) {
    Character::useSkill(skillName, target, 1);

    int str = getEffectiveStats().getSTR();
    heal(static_cast<int>(str * 0.25f));
    clampHP();
    // std::cout << name << " recovers " << healAmount << " HP from inner strength!" << std::endl;
}

void Fighter::levelUp() {
    // Hitung bonus STR lama dari level sebelumnya
    float scaleBefore = static_cast<float>(level) / 100.0f;
    int oldBonusSTR = static_cast<int>(45.0f * pow(scaleBefore, 1.4f));
    baseStats.setBonusStats("STR", (-1)*oldBonusSTR);

    // Naik level
    Character::levelUp();

    // Hitung bonus STR baru
    float scaleAfter = static_cast<float>(level) / 100.0f;
    int newBonusSTR = static_cast<int>(45.0f * pow(scaleAfter, 1.4f));
    baseStats.setSTR(baseStats.getSTR() + newBonusSTR);
}

void Fighter::setSkillTree() {
    std::cout << name << "'s Fighter skill tree is initialized." << std::endl;
    // Future implementation
}
