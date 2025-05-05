#include "skill/skill/Skill.hpp"
#include "unit/Unit.hpp"
#include "util/RandomHelper.hpp"
#include <iostream>

Skill::Skill(const std::string& name, int manaCost, int cooldown, TargetType targetType, SkillType skillType,
               std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffect,
               std::vector<std::pair<std::shared_ptr<Effect>, float>> casterEffect, bool isPhysical, float statMultiplier)
    : name(name), manaCost(manaCost), cooldown(cooldown), targetType(targetType), skillType(skillType),
      targetEffect(targetEffect), casterEffect(casterEffect), isPhysical(isPhysical), statMultiplier(statMultiplier) {}

Skill::Skill(const std::string& name, const std::string& desc, int manaCost, int cooldown, TargetType targetType, SkillType skillType,
        std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffect,
        std::vector<std::pair<std::shared_ptr<Effect>, float>> casterEffect, bool isPhysical, float statMultiplier)
        : name(name), description(desc), manaCost(manaCost), cooldown(cooldown), targetType(targetType), skillType(skillType),
        targetEffect(targetEffect), casterEffect(casterEffect), isPhysical(isPhysical), statMultiplier(statMultiplier) {}

Skill::~Skill() {
}
std::string Skill::getName() const { return name; }
int Skill::getManaCost() const { return manaCost; }
int Skill::getCooldown() const { return cooldown; }
std::vector<std::pair<std::shared_ptr<Effect>, float>> Skill::getTargetEffect() const { return targetEffect; }
std::vector<std::pair<std::shared_ptr<Effect>, float>> Skill::getCasterEffect() const { return casterEffect; }
SkillType Skill::getSkillType() const { return skillType; }
TargetType Skill::getTargetType() const { return targetType; }
std::string Skill::getDescription() const {return description; }
void Skill::setName(std::string name) { this->name = name; }
void Skill::setManaCost(int manaCost) { this->manaCost = manaCost; }
void Skill::setCooldown(int cooldown) { this->cooldown = cooldown; }
void Skill::setTargetType(TargetType target) { this->targetType = target; }
void Skill::setSkillType(SkillType skill) { this->skillType = skill; }
void Skill::setDescription(std::string desc) { description = desc; }

void Skill::addCasterEffect(std::shared_ptr<Effect> effect, float prob){
    casterEffect.push_back({effect, prob});
}

/*
 * @brief Only call this inside unit.useSkill()
 */
void Skill::cast(Unit* caster, std::vector<Unit*> targets, float multiplier)
// multiplier dari computeMultiplier(buat crit/modifying effect), 
// statMultiplier dari constructor(base multiplier. contoh: deals 50% INT -> statMultiplier = 0.5)
{
        if (caster->getCurrentMana() < manaCost) {
                std::cout << "Not enough mana to cast " << name << "!\n";
                return;
        }
        caster->setCurrentMP(caster->getCurrentMana() - manaCost);

        // Apply damage
        if (skillType == SkillType::DAMAGE_SKILL) 
        { 
                if (isPhysical) 
                {
                        for (Unit* target : targets) 
                        {
                                if (target->onDamageTaken(caster, caster->getEffectiveStats().getSTR()*multiplier*statMultiplier, isPhysical) > 0) 
                                {
                                        caster->onSuccessfulSkillHit(target);
                                        applyEffects(caster, target, targetEffect);
                                }
                        }
                }
                else {
                        for (Unit* target : targets) 
                        {
                                if (target->onDamageTaken(caster, caster->getEffectiveStats().getINT()*multiplier*statMultiplier, isPhysical) > 0) 
                                {
                                        applyEffects(caster, target, targetEffect);
                                }
                        }
                }
        }
        else 
        {
                for (Unit* target : targets) 
                {
                        applyEffects(caster, target, targetEffect);
                }
        }
        // Apply caster effects
        applyEffects(caster, caster, casterEffect);
}

void Skill::applyEffects(Unit* caster, Unit* target, std::vector<std::pair<std::shared_ptr<Effect>, float>> effects) 
{
        for (const auto& effect : effects) 
        {
                if (RandomUtil::getFloat(0,100) <= effect.second) {
                        effect.first->apply(caster, target);
                }
        }
}
