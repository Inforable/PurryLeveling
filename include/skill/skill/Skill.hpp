#ifndef _SKILL_HPP
#define _SKILL_HPP

#include <string>
#include <vector>
#include <memory>
#include "effect/Effect.hpp"

class Unit; // forward declaration
enum class TargetType {
  SINGLE_ENEMY,
  ALL_ENEMY,
  SINGLE_ALLY,
  ALL_ALLY,
  MINION,
  SINGLE_TARGET,
  SELF
};

enum class SkillType {
  DAMAGE_SKILL,
  EFFECT_SKILL,
  PASSIVE_SKILL
};

class Skill {
  protected:
    std::string name;
    int manaCost;
    int cooldown;
    std::vector<std::pair<std::shared_ptr<Effect>, int>> targetEffect; // Effect and probability (1-100)
    std::vector<std::pair<std::shared_ptr<Effect>, int>> casterEffect;
    TargetType targetType;
    SkillType skillType;
    bool isPhysical = true;
      
  public:
    /*
      Constructor for Skill
    */
    Skill(const std::string& name, int manaCost, int cooldown, TargetType targetType, SkillType skillType, 
          std::vector<std::pair<std::shared_ptr<Effect>, int>> targetEffect, 
          std::vector<std::pair<std::shared_ptr<Effect>, int>> casterEffect, bool isPhysical = true);
    ~Skill();

    // Getters
    std::string getName() const;
    int getManaCost() const;
    int getCooldown() const;
    std::vector<std::pair<std::shared_ptr<Effect>, int>> getTargetEffect() const;
    std::vector<std::pair<std::shared_ptr<Effect>, int>> getCasterEffect() const;
    SkillType getSkillType() const;
    TargetType getTargetType() const;

    // Setters
    void setName(std::string name);
    void setManaCost(int manaCost);
    void setCooldown(int cooldown);
    void setSkillType(SkillType);
    void setTargetType(TargetType);

    void addCasterEffect(std::shared_ptr<Effect>, float prob = 100.0f);

    virtual void cast(Unit* caster, std::vector<Unit*> targets, float damageMultiplier);
};

#endif