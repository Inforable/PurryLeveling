#include "unit/character/Mage.hpp"
#include <iostream>
#include <cstdlib> // for rand()
#include <cmath>   // for pow()

Mage::Mage(const std::string& name)
    : Character(name) {
    extraMana = 5.0f; // Tambahan mana setiap basic attack
    this->skillTree = new SkillTree("Mage"/*, *this*/);

    // initIdleFromSheet(
    //     "assets/images/unit/character/mage/Mage-Idle.png",
    //     100, 100, 6, 24, 24, 6.f, 125.f);
}

Mage::Mage() : Character() {
    extraMana = 5.0f;
    this->skillTree = new SkillTree("Mage"/*, *this*/);

    // initIdleFromSheet(
    //     "assets/images/unit/character/mage/Mage-Idle.png",
    //     100, 100, 6, 24, 24, 6.f, 125.f);
}

Mage::Mage(std::string name, int level, int exp, int mastery, SkillTree* skillTree, Inventory* equipped)
    : Character(name, level, exp, mastery, skillTree, equipped) {
    
        float scale = Stats::getScale(level);
    
        extraMana = 5.0f + (scale * 10.0f);
        baseStats.setBonusStats("INT", static_cast<int>(50.0f * pow(scale, 1.4f)));

        if (skillTree == nullptr) {
            this->skillTree = new SkillTree("Mage"/*, *this*/);
        }
    
        // initIdleFromSheet(
        //     "assets/images/unit/character/mage/Mage-Idle.png",
        //     100, 100, 6, 24, 24, 6.f, 125.f);
    }
    
Mage::Mage(std::string name, int level, int exp, int mastery, SkillTree* skillTree) : Character(name, level, exp, mastery, skillTree) {
    
    float scale = Stats::getScale(level);

    extraMana = 5.0f + (scale * 10.0f);
    baseStats.setBonusStats("INT", static_cast<int>(50.0f * pow(scale, 1.4f)));

    // initIdleFromSheet(
    //     "assets/images/unit/character/mage/Mage-Idle.png",
    //     100, 100, 6, 24, 24, 6.f, 125.f);
}

void Mage::attack(Unit* target) {
    int damage = getEffectiveStats().getINT() / 2; // Mage basic attack bisa based on INT
    std::cout << name << " casts a small spell on " << target->getName()
              << " for " << damage << " damage!" << std::endl;
    // target->takeDamage(damage);

    restoreMana(static_cast<int>(extraMana));
    std::cout << name << " restores " << extraMana << " mana from attacking!" << std::endl;
}

// void Mage::takeDamage(int amount) {
//     Character::takeDamage(amount); // Mage pakai default damage dulu
// }

bool Mage::useSkill(const std::string& skillName, std::vector<Unit*> target) {
}

void Mage::levelUp() {
    // Reset old INT bonus
    float scaleBefore = static_cast<float>(level) / 100.0f;
    int oldBonusINT = static_cast<int>(50.0f * pow(scaleBefore, 1.4f));
    baseStats.setBonusStats("INT", (-1) * oldBonusINT);

    // Naik level
    Character::levelUp();

    // Apply new bonus INT
    float scaleAfter = static_cast<float>(level) / 100.0f;
    int newBonusINT = static_cast<int>(50.0f * pow(scaleAfter, 1.4f));
    baseStats.setBonusStats("INT", newBonusINT);
    extraMana = 5.0f + (scaleAfter * 10.0f);
}

void Mage::setSkillTree() {
    std::cout << name << "'s Mage skill tree is initialized." << std::endl;
}

std::string Mage::getClassName() const {
    return "Mage";
}