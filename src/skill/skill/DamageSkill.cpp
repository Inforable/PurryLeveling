// #include "skill/skill/DamageSkill.hpp"
// #include "unit/Unit.hpp"
// #include <iostream>

// DamageSkill::DamageSkill(std::string name, int manaCost, int cooldown, TargetType targetType, SkillType skillType,
//                            std::vector<std::pair<std::shared_ptr<Effect>, int>> targetEffect,
//                            std::vector<std::pair<std::shared_ptr<Effect>, int>> casterEffect,
//                            int damageMultiplier, bool isPhysicalDamage)
//     : Skill(name, manaCost, cooldown, targetType, skillType, targetEffect, casterEffect),
//       damageMultiplier(damageMultiplier), isPhysicalDamage(true) {}

// DamageSkill:: ~DamageSkill() {}

// void DamageSkill::cast(Unit* caster, std::vector<Unit*> targets, float casterDamageMultiplier) {
//     // Check if caster has enough mana
//     if (caster->getCurrentMana() < manaCost) {
//         std::cout << "Not enough mana to cast " << name << "!\n";
//         return;
//     }

//     // Deduct mana cost from caster
//     caster->setCurrentMP(caster->getCurrentMana() - manaCost);

//     // Deals damage to each target
//     for (Unit* target : targets) {
//         int damage = 0;
//         if (isPhysicalDamage) {
//             damage += damageMultiplier * caster->getEffectiveStats().getSTR();
//         } else {
//             damage += damageMultiplier * caster->getEffectiveStats().getINT();
//         }
//         target->onDamageTaken(caster, damage); // Apply damage to the target
//     }

//     // Apply target effects
//     for (Unit* target : targets) {
//         for (const auto& effect : targetEffect) {
//             effect.first->apply(caster, target);
//         }
//     }

//     // Apply caster effects
//     for (const auto& effect : casterEffect) {
//         effect.first->apply(caster, caster);
//     }

// }