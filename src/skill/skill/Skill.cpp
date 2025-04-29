#include "skill/skill/Skill.hpp"
#include "unit/Unit.hpp"
#include <iostream>

Skill::Skill(std::string name, int manaCost, int cooldown, TargetType targetType, SkillType skillType,
               std::vector<std::pair<Effect*, int>> targetEffect,
               std::vector<std::pair<Effect*, int>> casterEffect)
    : name(name), manaCost(manaCost), cooldown(cooldown), targetType(targetType), skillType(skillType),
      targetEffect(targetEffect), casterEffect(casterEffect) {}
Skill::~Skill() {
    for (auto& effect : targetEffect) {
        delete effect.first;
    }
    for (auto& effect : casterEffect) {
        delete effect.first;
    }
}
std::string Skill::getName() const { return name; }
int Skill::getManaCost() const { return manaCost; }
int Skill::getCooldown() const { return cooldown; }
std::vector<std::pair<Effect*, int>> Skill::getTargetEffect() const { return targetEffect; }
std::vector<std::pair<Effect*, int>> Skill::getCasterEffect() const { return casterEffect; }
SkillType Skill::getSkillType() const { return skillType; }
TargetType Skill::getTargetType() const { return targetType; }
void Skill::setName(std::string name) { this->name = name; }
void Skill::setManaCost(int manaCost) { this->manaCost = manaCost; }
void Skill::setCooldown(int cooldown) { this->cooldown = cooldown; }
void Skill::setTargetType(TargetType target) { this->targetType = target; }
void Skill::setSkillType(SkillType skill) { this->skillType = skill; }

void Skill::addCasterEffect(Effect* effect, float prob){
    casterEffect.push_back({effect, prob});
}

void Skill::cast(Unit* caster, std::vector<Unit*> targets, float damageMultiplier) {
    // Check if caster has enough mana
    if (caster->getCurrentMana() < manaCost) {
        std::cout << "Not enough mana to cast " << name << "!\n";
        return;
    }
    std::cout << "masuk8" << std::endl;
    caster->setCurrentMP(caster->getCurrentMana() - manaCost);

    // Apply target effects
    std::cout << "masuk9" << std::endl;
    for (Unit* target : targets) {
        for (const auto& effect : targetEffect) {
            effect.first->apply(caster, target);
            std::cout << "masuk10" << std::endl;
        }
    }

    // Apply caster effects
    for (const auto& effect : casterEffect) {
      effect.first->apply(caster, caster);
  }
}

