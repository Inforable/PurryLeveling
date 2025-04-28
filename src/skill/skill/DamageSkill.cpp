#include "skill/DamageSkill.hpp"
#include "unit/Unit.hpp"

DamageSkill::DamageSkill(std::string name, int manaCost, int cooldown, TargetType targetType, SkillType skillType,
                           std::vector<std::pair<Effect*, int>> targetEffect,
                           std::vector<std::pair<Effect*, int>> casterEffect,
                           int damageMultiplier, bool isPhysicalDamage);
    : Skill(name, manaCost, cooldown, targetType, skillType, targetEffect, casterEffect),
      damageMultiplier(damageMultiplier), isMagicalDamage(false) {}

DamageSkill:: ~DamageSkill() {}

void DamageSkill::cast(Unit* caster, std::vector<Unit*> targets, float casterDamageMultiplier) {
    // Check if caster has enough mana
    if (caster->getCurrentMana() < manaCost) {
        std::cout << "Not enough mana to cast " << name << "!\n";
        return;
    }

    // Deduct mana cost from caster
    caster->setCurrentMP(caster->getCurrentMana() - manaCost);

    // Deals damage to each target
    for (Unit* target : targets) {
        if (isPhysicalDamage) {
            int damage = damageMultiplier * caster->getEffectiveStats().getSTR();
        } else {
            int damage = damageMultiplier * caster->getEffectiveStats().getINT();
        }
        target->takeDamage(caster, damage); // Apply damage to the target
    }

    // Apply target effects
    for (Unit* target : targets) {
        for (const auto& effect : targetEffect) {
            effect.first->apply(caster, target);
        }
    }

    // Apply caster effects
    for (const auto& effect : casterEffect) {
        effect.first->apply(caster, caster);
    }

}