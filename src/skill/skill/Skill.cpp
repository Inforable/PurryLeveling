#include "skill/skill/Skill.hpp"
#include "unit/Unit.hpp"
#include <iostream>

Skill::Skill(const std::string& name, int manaCost, int cooldown, TargetType targetType, SkillType skillType,
               std::vector<std::pair<std::shared_ptr<Effect>, int>> targetEffect,
               std::vector<std::pair<std::shared_ptr<Effect>, int>> casterEffect, bool isPhysical, float statMultiplier)
    : name(name), manaCost(manaCost), cooldown(cooldown), targetType(targetType), skillType(skillType),
      targetEffect(targetEffect), casterEffect(casterEffect), isPhysical(isPhysical), statMultiplier(statMultiplier) {}
Skill::~Skill() {
}
std::string Skill::getName() const { return name; }
int Skill::getManaCost() const { return manaCost; }
int Skill::getCooldown() const { return cooldown; }
std::vector<std::pair<std::shared_ptr<Effect>, int>> Skill::getTargetEffect() const { return targetEffect; }
std::vector<std::pair<std::shared_ptr<Effect>, int>> Skill::getCasterEffect() const { return casterEffect; }
SkillType Skill::getSkillType() const { return skillType; }
TargetType Skill::getTargetType() const { return targetType; }
void Skill::setName(std::string name) { this->name = name; }
void Skill::setManaCost(int manaCost) { this->manaCost = manaCost; }
void Skill::setCooldown(int cooldown) { this->cooldown = cooldown; }
void Skill::setTargetType(TargetType target) { this->targetType = target; }
void Skill::setSkillType(SkillType skill) { this->skillType = skill; }

void Skill::addCasterEffect(std::shared_ptr<Effect> effect, float prob){
    casterEffect.push_back({effect, prob});
}

void Skill::cast(Unit* caster, std::vector<Unit*> targets, float multiplier) {
    // Check if caster has enough mana
    if (caster->getCurrentMana() < manaCost) {
        std::cout << "Not enough mana to cast " << name << "!\n";
        return;
    }
    // std::cout << "masuk8" << std::endl;
    caster->setCurrentMP(caster->getCurrentMana() - manaCost);

    // Apply damage
    if (skillType == SkillType::DAMAGE_SKILL) { 
    // std::cout << "masuk21" << std::endl;
        if (isPhysical) {
            // std::cout << "masuk22" << std::endl;
            for (Unit* target : targets) {
                // std::cout << "masuk24" << std::endl;
                target->onDamageTaken(caster, caster->getEffectiveStats().getSTR()*multiplier*statMultiplier, isPhysical);
            }
            // std::cout << "masuk23" << std::endl;
        }
        else {
            for (Unit* target : targets) {
                target->onDamageTaken(caster, caster->getEffectiveStats().getINT()*multiplier*statMultiplier, isPhysical);
            }
        }
    }   
    // Apply target effects
    // std::cout << "masuk9" << std::endl;
    for (Unit* target : targets) {
        // std::cout << "999" << std::endl;
        
        for (const auto& effect : targetEffect) {
            // std::cout << "masuk sinii" << std::endl;
            // std::cout << effect.first->getName() << std::endl;
            effect.first->apply(caster, target);
            //std::cout << "masuk10pt2" << std::endl;
        }
    }

    // Apply caster effects
    for (const auto& effect : casterEffect) {
        // std::cout << "watdehel knp ke sini" << std::endl;
        effect.first->apply(caster, caster);
  }
}

