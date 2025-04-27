#pragma once

#include "skill/Skill.hpp"

class DamageSkill : public Skill {
    private:
        int damageMultiplier;
        bool isPhysicalDamage;
    public:
        DamageSkill(std::string name, int manaCost, int cooldown, TargetType targetType, SkillType skillType,
                    std::vector<std::pair<Effect*, int>> targetEffect,
                    std::vector<std::pair<Effect*, int>> casterEffect,
                    int damageMultiplier, bool isPhysicalDamage);
        ~DamageSkill();

        void cast(Unit* caster, std::vector<Unit*> targets) override;
};