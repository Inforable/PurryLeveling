#include "skill/skillFactory/BerserkerSkillFactory.hpp"
#include "effect/lasting/VulnerableEffect.hpp"
#include "effect/lasting/StrengthenEffect.hpp"
#include "effect/lasting/SpeedUpEffect.hpp"
#include "memory"

#include "skill/skillFactory/BerserkerSkillFactory.hpp"

static std::vector<std::pair<std::shared_ptr<Effect>, float>> emptyEffects;

std::shared_ptr<Skill> BerserkerSkillFactory::CreatePassive() {
  return std::make_shared<Skill>(
    "Crescendo",
    "Gain 5% increased strength each time you take damage.",
    0,
    0,
    TargetType::SELF,
    SkillType::PASSIVE_SKILL,
    emptyEffects,
    emptyEffects
);
}

std::shared_ptr<Skill> BerserkerSkillFactory::CreatePassive1() {
  return std::make_shared<Skill>(
    "Crescendo II",
    "Gain 8% increased strength each time you take damage.",
    0,
    0,
    TargetType::SELF,
    SkillType::PASSIVE_SKILL,
    emptyEffects,
    emptyEffects
);
}

std::shared_ptr<Skill> BerserkerSkillFactory::CreatePassiveA() {
  return std::make_shared<Skill>(
    "Agitato",
    "Gain 10% increased strength each time you take damage, up to a maximum of 100%.",
    0,
    0,
    TargetType::SELF,
    SkillType::PASSIVE_SKILL,
    emptyEffects,
    emptyEffects
);
}

std::shared_ptr<Skill> BerserkerSkillFactory::CreatePassiveB() {
  return std::make_shared<Skill>(
    "Pianoforte",
    "Gain 5% increased strength and 3% increased speed each time you take damage.",
    0,
    0,
    TargetType::SELF,
    SkillType::PASSIVE_SKILL,
    emptyEffects,
    emptyEffects
);
}

std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive1(Character& owner) {
  int manaCost = 10 + owner.getLevel() * 5;
  return std::make_shared<Skill>(
    "Great Strike",
    "Deal 150% of your strength as damage to a single enemy.",
    manaCost,
    2,
    TargetType::SINGLE_ENEMY,
    SkillType::DAMAGE_SKILL,
    emptyEffects,
    emptyEffects
);
}


std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive11(Character& owner) {
  int manaCost = 50 + owner.getLevel() * 5;
  return std::make_shared<Skill>(
    "Great Strike II",
    "Deal 200% of your strength as damage to a single enemy.",
    manaCost,
    2,
    TargetType::SINGLE_ENEMY,
    SkillType::DAMAGE_SKILL,
    emptyEffects,
    emptyEffects
);
}

std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive1A(Character& owner) {
  int manaCost = 100 + owner.getLevel() * 10;
  return std::make_shared<Skill>(
    "Bash",
    "Deal 250% of your strength as damage to a single enemy with a chance to stun.",
    manaCost,
    2,
    TargetType::SINGLE_ENEMY,
    SkillType::DAMAGE_SKILL,
    emptyEffects,
    emptyEffects
);
}

std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive1B(Character& owner) {
  int manaCost = 100 + owner.getLevel() * 10;
  return std::make_shared<Skill>(
    "Crashout",
    "Deal 150% of your strength as damage to all enemies.",
    manaCost,
    2,
    TargetType::ALL_ENEMY,
    SkillType::DAMAGE_SKILL,
    emptyEffects,
    emptyEffects
);
}

std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive2(Character& owner) {
  int manaCost = 50 + owner.getLevel() * 10;
  auto vulnerable = std::make_shared<VulnerableEffect>("Vulnerable", "Takes 30% more damage", 2, false, 1.3f);
  std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{vulnerable, 100}};

  return std::make_shared<Skill>(
    "Opening Blow",
    "Deal damage and make the target vulnerable, taking 30% more damage for 2 turns.",
    manaCost,
    2,
    TargetType::SINGLE_ENEMY,
    SkillType::DAMAGE_SKILL,
    targetEffects,
    emptyEffects,
    true
);
}

std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive21(Character& owner) {
  int manaCost = 50 + owner.getLevel() * 10;
  auto vulnerable = std::make_shared<VulnerableEffect>("Vulnerable", "Takes 50% more damage", 2, false, 1.5f);
  std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{vulnerable, 100}};

  return std::make_shared<Skill>(
    "Opening Blow II",
    "Deal damage and make the target vulnerable, taking 50% more damage for 2 turns.",
    manaCost,
    2,
    TargetType::SINGLE_ENEMY,
    SkillType::DAMAGE_SKILL,
    targetEffects,
    emptyEffects,
    true
);
}

std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive2A(Character& owner) {
  int manaCost = 500 + owner.getLevel() * 10;
  auto vulnerable = std::make_shared<VulnerableEffect>("Vulnerable", "Takes double damage", 2, false, 2.0f);
  std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{vulnerable, 100}};

  return std::make_shared<Skill>(
    "Opening Blow III",
    "Deal damage and make the target vulnerable, taking double damage for 2 turns.",
    manaCost,
    4,
    TargetType::SINGLE_ENEMY,
    SkillType::DAMAGE_SKILL,
    targetEffects,
    emptyEffects,
    true
);
}

std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive2B(Character& owner) {
  int manaCost = 500 + owner.getLevel() * 10;
  return std::make_shared<Skill>(
    "Desperate Strike",
    "Deal damage proportional to your missing health. The lower your HP, the higher the damage.",
    manaCost,
    4,
    TargetType::SINGLE_ENEMY,
    SkillType::DAMAGE_SKILL,
    emptyEffects,
    emptyEffects,
    true
);

}


std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive3(Character& owner) {
  int manaCost = 50 + owner.getLevel() * 5;
  auto strengthen = std::make_shared<StrengthenEffect>("Warsong", "Deal 30% more damage", 3, true, false, 1.3f);
  std::vector<std::pair<std::shared_ptr<Effect>, float>> casterEffects = {{strengthen, 100}};

  return std::make_shared<Skill>(
    "Warsong",
    "Increase an ally's damage by 30% for 3 turns.",
    manaCost,
    2,
    TargetType::SINGLE_ALLY,
    SkillType::EFFECT_SKILL,
    emptyEffects,
    casterEffects
);
}

std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive31(Character& owner) {
  int manaCost = 100 + owner.getLevel() * 10;
  auto strengthen = std::make_shared<StrengthenEffect>("Warsong II", "Deal 50% more damage", 3, true, false, 1.5f);
  std::vector<std::pair<std::shared_ptr<Effect>, float>> casterEffects = {{strengthen, 100}};

  return std::make_shared<Skill>(
    "Warsong II",
    "Increase an ally's damage by 50% for 3 turns.",
    manaCost,
    2,
    TargetType::SINGLE_ALLY,
    SkillType::EFFECT_SKILL,
    emptyEffects,
    casterEffects
);
}

std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive3A(Character& owner) {
  int manaCost = 100 + owner.getLevel() * 10;
  auto speedUp = std::make_shared<SpeedUpEffect>("Inspire", "Speed is doubled", 5, true, false, 2.0f);
  std::vector<std::pair<std::shared_ptr<Effect>, float>> casterEffects = {{speedUp, 100}};

  return std::make_shared<Skill>(
    "Inspire",
    "Double an ally's speed for 5 turns.",
    manaCost,
    4,
    TargetType::SINGLE_ALLY,
    SkillType::EFFECT_SKILL,
    emptyEffects,
    casterEffects
);
}

std::shared_ptr<Skill> BerserkerSkillFactory::CreateActive3B(Character& owner) {
  // Bloodletting has 0 mana cost and applies a side-effect on cast
  return std::make_shared<Skill>(
    "Bloodletting",
    "Sacrifice 25% of your current HP to increase your strength by 40% for the rest of the battle.",
    0,
    0,
    TargetType::SELF,
    SkillType::EFFECT_SKILL,
    emptyEffects,
    emptyEffects
);

}


std::shared_ptr<Skill> BerserkerSkillFactory::CreateGodlike() {
  return std::make_shared<Skill>(
    "Presto",
    "When below 25% HP, gain 100% increased strength and 50% increased speed.",
    0,
    0,
    TargetType::SELF,
    SkillType::PASSIVE_SKILL,
    emptyEffects,
    emptyEffects
);
}