// #ifndef DAMAGE_SKILL_HPP
// #define DAMAGE_SKILL_HPP
// #include "skill/skill/Skill.hpp"


// class DamageSkill : public Skill {
//     protected:
//         int damageMultiplier;
//         bool isPhysicalDamage;
//     public:
//         DamageSkill(std::string name, int manaCost, int cooldown, TargetType targetType, SkillType skillType,
//                     std::vector<std::pair<std::shared_ptr<Effect>, int>> targetEffect,
//                     std::vector<std::pair<std::shared_ptr<Effect>, int>> casterEffect,
//                     int damageMultiplier, bool isPhysicalDamage);
//         ~DamageSkill();

//         void cast(Unit* caster, std::vector<Unit*> targets, float characterDamageMultiplier) override;
// };

// #endif