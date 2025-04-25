#include "character/Assassin.hpp"
#include "character/Assassin.hpp"
#include <iostream>

Assassin::Assassin(const std::string& name)
    : Character(name)
{
    crit_chance = 25;       // Default 25% at level 1
    crit_multiplier = 2;    // Default 2x at level 1
    initIdleFromSheet(
        "assets/images/unit/character/assassin/Assassin-Idle.png",
        32, 32, 10, 32, 32, 8.f, 125.f);
}

void Assassin::attack(Unit* target) {
    int baseDamage = getEffectiveStats().getSTR();
    int roll = rand() % 100;
    int damage = baseDamage;

    if (roll < crit_chance) {
        damage *= crit_multiplier;
        std::cout << name << " lands a critical hit!" << std::endl;
    }

    std::cout << name << " attacks " << target->getName()
              << " for " << damage << " damage!" << std::endl;
    target->takeDamage(damage);
}

void Assassin::useSkill(const std::string& skillName, Unit* target) {
    std::cout << name << " prepares to use skill: " << skillName << std::endl;
    Character::useSkill(skillName, target);
}

void Assassin::levelUp() {
    level++;
    baseStats.setSPD(baseStats.getSPD() + 3);  // Speed increase
    baseStats.setSTR(baseStats.getSTR() + 2);  // Damage scaling
    baseStats.setHPM(baseStats.getHPM() + 10); // Fragile growth

    crit_chance = 25 + (level - 1) * (25 / 49);        // scale to 50% at level 50
    crit_multiplier = 2 + ((level - 1) * (4 / 49));    // scale to 6x at level 50
}

void Assassin::setSkillTree() {
    // This is a placeholder for skill tree setup
    // skillTree = new SkillTree(...);
    std::cout << name << "'s skill tree is initialized.\n";
}
