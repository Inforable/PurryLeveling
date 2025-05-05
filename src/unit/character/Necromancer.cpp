#include "unit/character/Necromancer.hpp"
#include <iostream>
#include <cstdlib> // for rand()
#include <cmath>   // for pow()

Necromancer::Necromancer(const std::string& name)
    : Character(name) {
    summon = 0;
    summonChance = 0.2f; // 20% summon chance by default
    this->skillTree = new SkillTree("Necromancer"/*, *this*/);

    // initIdleFromSheet(
    //     "assets/images/unit/character/mage/Mage-Idle.png",
    //     21, 21, 4, 19, 19, 6.f, 125.f);
}

Necromancer::Necromancer() : Character() {
    summon = 0;
    summonChance = 0.2f;
    this->skillTree = new SkillTree("Necromancer"/*, *this*/);

    // initIdleFromSheet(
    //     "assets/images/unit/character/mage/Mage-Idle.png",
    //     21, 21, 4, 19, 19, 6.f, 125.f);
}

Necromancer::Necromancer(std::string name, int level, int exp, int mastery, SkillTree* skillTree, Inventory* equipped)
    : Character(name, level, exp, mastery, skillTree, equipped) {
    
        float scale = Stats::getScale(level);
    
        summon = 0;
        summonChance = 0.2f + 0.1f * scale; // Scaling summon chance
        baseStats.setBonusStats("INT", static_cast<int>(50.0f * pow(scale, 1.4f)));

        if (skillTree == nullptr) {
            this->skillTree = new SkillTree("Necromancer"/*, *this*/);
        }
    
        // initIdleFromSheet(
        //     "assets/images/unit/character/mage/Mage-Idle.png",
        //     21, 21, 4, 19, 19, 6.f, 125.f);
    }
    
Necromancer::Necromancer(std::string name, int level, int exp, int mastery, SkillTree* skillTree) : Character(name, level, exp, mastery, skillTree) {
    
    float scale = Stats::getScale(level);

    summon = 0;
    summonChance = 0.2f + 0.1f * scale; // Scaling summon chance
    baseStats.setBonusStats("INT", static_cast<int>(50.0f * pow(scale, 1.4f)));

    // initIdleFromSheet(
    //     "assets/images/unit/character/mage/Mage-Idle.png",
    //     21, 21, 4, 19, 19, 6.f, 125.f);
}

void Necromancer::attack(Unit* target) {
    int baseDamage = getEffectiveStats().getINT() / 2;

    // Normal attack
    std::cout << name << " casts dark magic at " << target->getName()
              << " for " << baseDamage << " damage!" << std::endl;
    target->onDamageTaken(this, baseDamage, true);

    // Try to summon a minion
    float roll = static_cast<float>(rand()) / RAND_MAX;
    if (roll < summonChance) {
        summon++;
        std::cout << name << " summons a new minion! Total minions: " << summon << std::endl;
    }

    // Minions attack next turn
    if (summon > 0) {
        int minionDamage = static_cast<int>(getEffectiveStats().getINT() * 0.3f * summon);
        std::cout << name << "'s minions deal " << minionDamage << " extra damage!" << std::endl;
        target->onDamageTaken(this, minionDamage, true);
    }
}

bool Necromancer::useSkill(const std::string& skillName, std::vector<Unit*> target) {
    std::cout << name << " uses forbidden magic: " << skillName << "!" << std::endl;

    int INT = getEffectiveStats().getINT();
    // useSkill(skillName, target, INT);

    // TO-DO : Make Event Listener
    // restoreHP(static_cast<int>(INT * 0.5f));
}

void Necromancer::levelUp() {
    // Reset old INT bonus
    float scaleBefore = static_cast<float>(level) / 100.0f;
    int oldBonusINT = static_cast<int>(50.0f * pow(scaleBefore, 1.4f));
    baseStats.setBonusStats("INT", (-1) * oldBonusINT);

    // Level up base stats
    Character::levelUp();

    // Apply new bonus INT
    float scaleAfter = static_cast<float>(level) / 100.0f;
    int newBonusINT = static_cast<int>(50.0f * pow(scaleAfter, 1.4f));
    baseStats.setBonusStats("INT", newBonusINT);
}

void Necromancer::reset() {
    summon = 0;
    Character::reset();
}

void Necromancer::setSkillTree() {
    std::cout << name << "'s Necromancer skill tree is initialized." << std::endl;
}

std::string Necromancer::getClassName() const {
    return "Necromancer";
}