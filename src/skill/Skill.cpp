#include "skill/Skill.hpp"

Skill::Skill(std::string name, int manaCost, int masteryCost, int baseDamage, float effectChance)
  : name(name), manaCost(manaCost), masteryCost(masteryCost),
    baseDamage(baseDamage), effectChance(effectChance) {}

Skill::~Skill() {}

std::string Skill::getName() const {
  return name;
}

int Skill::getManaCost() const {
  return manaCost;
}

int Skill::getMasteryCost() const {
  return masteryCost;
}

int Skill::getBaseDamage() const {
  return baseDamage;
}

float Skill::getEffectChance() const {
  return effectChance;
}

std::vector<Effect*> Skill::getEffects() const {
  return effects;
}

std::vector<std::string> Skill::getChildSkillNames() const {
  return childSkillNames;
}

void Skill::addEffect(Effect* effect) {
  effects.push_back(effect);
}

void Skill::addChildSkill(const std::string& skillName) {
  childSkillNames.push_back(skillName);
}