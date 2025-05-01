#include "skill/skillFactory/AssassinSkillFactory.hpp"
#include "effect/lasting/CritChanceEffect.hpp"
#include "effect/lasting/PoisonEffect.hpp"
#include "effect/lasting/SleepEffect.hpp"
#include "effect/lasting/VulnerableEffect.hpp"
#include "effect/lasting/BlindEffect.hpp"
#include "effect/instant/SpecialExecuteEffect.hpp"
#include "effect/lasting/ImmunityEffect.hpp"
#include "effect/lasting/HiddenEffect.hpp"
#include "effect/lasting/SpeedUpEffect.hpp"
#include "effect/lasting/DodgeUpEffect.hpp"
#include <vector>

static std::vector<std::pair<std::shared_ptr<Effect>, int>> emptyEffects;

std::shared_ptr<Skill> AssassinSkillFactory::CreatePassive() {
    std::shared_ptr<CritChanceEffect> critEffect = std::make_shared<CritChanceEffect>("Athena's Insight Effect", "+10% Crit Chance", -1, 10, false);
    std::vector<std::pair<std::shared_ptr<Effect>, int>> casterEffects = { {critEffect, 100} };

    return std::make_shared<Skill>("Athena's Insight", 0, 0, TargetType::SELF, SkillType::PASSIVE_SKILL, emptyEffects, casterEffects);
}

std::shared_ptr<Skill> AssassinSkillFactory::CreatePassive1() {
    std::shared_ptr<CritChanceEffect> critEffect = std::make_shared<CritChanceEffect>("Athena's Insight II Effect", "+15% Crit Chance", -1, 15, false);
    std::vector<std::pair<std::shared_ptr<Effect>, int>> casterEffects = { {critEffect, 100} };

    return std::make_shared<Skill>("Athena's Insight II", 0, 0, TargetType::SELF, SkillType::PASSIVE_SKILL, emptyEffects, casterEffects);
}

std::shared_ptr<Skill> AssassinSkillFactory::CreatePassiveA() {
    std::shared_ptr<CritChanceEffect> critEffect = std::make_shared<CritChanceEffect>("Athena's Insight III Effect", "+20% Crit Chance", -1, 20, false);
    std::vector<std::pair<std::shared_ptr<Effect>, int>> casterEffects = { {critEffect, 100} };

    return std::make_shared<Skill>("Athena's Insight III", 0, 0, TargetType::SELF, SkillType::PASSIVE_SKILL, emptyEffects, casterEffects);
}

std::shared_ptr<Skill> AssassinSkillFactory::CreatePassiveB() {
    std::shared_ptr<CritChanceEffect> stackCrit = std::make_shared<CritChanceEffect>("Athena's Insight IV Effect", "+6% Crit Chance per turn", -1, 6, true);
    std::vector<std::pair<std::shared_ptr<Effect>, int>> casterEffects = { {stackCrit, 100} };

    return std::make_shared<Skill>("Athena's Insight IV", 0, 0, TargetType::SELF, SkillType::PASSIVE_SKILL, emptyEffects, casterEffects);
}

std::shared_ptr<Skill> AssassinSkillFactory::CreateActive1() {
    std::shared_ptr<PoisonEffect> poison = std::make_shared<PoisonEffect>("Viper's Kiss", "Poison 25% STR", 3, false, false, 25);
    std::vector<std::pair<std::shared_ptr<Effect>, int>> targetEffects = { {poison, 100} };

    return std::make_shared<Skill>("Viper's Kiss", 10, 2, TargetType::SINGLE_ENEMY, SkillType::EFFECT_SKILL, targetEffects, emptyEffects);
}

std::shared_ptr<Skill> AssassinSkillFactory::CreateActive11() {
    std::shared_ptr<PoisonEffect> poison = std::make_shared<PoisonEffect>("Viper's Kiss II", "Poison 40% STR", 3, false, false, 40);
    std::vector<std::pair<std::shared_ptr<Effect>, int>> targetEffects = { {poison, 100} };

    return std::make_shared<Skill>("Viper's Kiss II", 50, 2, TargetType::SINGLE_ENEMY, SkillType::EFFECT_SKILL, targetEffects, emptyEffects);
}

std::shared_ptr<Skill> AssassinSkillFactory::CreateActive1A() {
    std::shared_ptr<SleepEffect> sleep =  std::make_shared<SleepEffect>("Slumberfang Sleep", "Sleep for 3 turns", 3, true, false);
    std::shared_ptr<VulnerableEffect> vulnerable = std::make_shared<VulnerableEffect>("Slumberfang Vulnerable", "+25% damage received", 3, false, 0.25);
    std::shared_ptr<PoisonEffect> poison = std::make_shared<PoisonEffect>("Slumberfang Poison", "Poison 40% STR", 3, false, false, 40);

    std::vector<std::pair<std::shared_ptr<Effect>, int>> targetEffects = {
        {sleep, 100},
        {vulnerable, 100},
        {poison, 15}
    };

    return std::make_shared<Skill>("Slumberfang A", 100, 2, TargetType::SINGLE_ENEMY, SkillType::EFFECT_SKILL, targetEffects, emptyEffects);
}

std::shared_ptr<Skill> AssassinSkillFactory::CreateActive1B() {
    std::shared_ptr<SleepEffect> sleep = std::make_shared<SleepEffect>("Slumberfang Sleep", "Sleep for 3 turns", 3, true, false);
    std::shared_ptr<PoisonEffect> poison = std::make_shared<PoisonEffect>("Slumberfang Poison", "Poison 40% STR", 3, false, false, 40);
    std::shared_ptr<VulnerableEffect> vulnerable = std::make_shared<VulnerableEffect>("Slumberfang Vulnerable", "+25% damage received", 3, false, 0.25);

    std::vector<std::pair<std::shared_ptr<Effect>, int>> targetEffects = {
        {sleep, 100},
        {poison, 100},
        {vulnerable, 15}
    };

    return std::make_shared<Skill>("Slumberfang B", 100, 2, TargetType::SINGLE_ENEMY, SkillType::EFFECT_SKILL, targetEffects, emptyEffects);
}

std::shared_ptr<Skill> AssassinSkillFactory::CreateActive2() {
//   auto skill = std::make_shared<Skill>(
//       "Phantom Veil",
//       "Hide for 3 turns. Lose 20% max mana each turn.",
//       100,
//       1,
//       SkillType::DAMAGE_SKILL,
//       30
//   );

  auto hidden = std::make_shared<HiddenEffect>(3, 0.2f); // 20% mana drain
  std::vector<std::pair<std::shared_ptr<Effect>, int>> casterEffects = {
    {hidden, 100},
  };

  return std::make_shared<Skill>("Phantom Veil", 100, 2, TargetType::SELF, SkillType::DAMAGE_SKILL, emptyEffects, casterEffects);
}

std::shared_ptr<Skill> AssassinSkillFactory::CreateActive21() {
  auto hidden = std::make_shared<HiddenEffect>(3, 0.1f); // 10% mana drain
  std::vector<std::pair<std::shared_ptr<Effect>, int>> casterEffects = {
    {hidden, 100},
  };

  return std::make_shared<Skill>(
      "Phantom Veil II",
      100,
      2,
      TargetType::SELF,
      SkillType::DAMAGE_SKILL,
      emptyEffects, // empty targetEffects
      casterEffects
  );
}

std::shared_ptr<Skill> AssassinSkillFactory::CreateActive2A() {
  auto hidden = std::make_shared<HiddenEffect>(3, 0.0f); // No mana drain
  std::vector<std::pair<std::shared_ptr<Effect>, int>> casterEffects = {
    {hidden, 100},
  };

  return std::make_shared<Skill>(
      "Phantom Veil III",
      100,
      3,
      TargetType::SELF,
      SkillType::DAMAGE_SKILL,
      emptyEffects,
      casterEffects
  );
}


std::shared_ptr<Skill> AssassinSkillFactory::CreateActive2B() {
  auto speedUp = std::make_shared<SpeedUpEffect>(3, 3.0f);    // 3x speed
  auto dodgeUp = std::make_shared<DodgeUpEffect>(3, 20.0f);   // +20% dodge

  std::vector<std::pair<std::shared_ptr<Effect>, int>> casterEffects = {
    {speedUp, 100},
    {dodgeUp, 100},
  };

  return std::make_shared<Skill>(
      "Zephyrus' Wind",
      100,
      4,
      TargetType::SELF,
      SkillType::EFFECT_SKILL,
      emptyEffects,
      casterEffects
  );
}


std::shared_ptr<Skill> AssassinSkillFactory::CreateActive3() {
    std::shared_ptr<CritChanceEffect> critBuff = std::make_shared<CritChanceEffect>("Tyche's Blessing Buff", "+20% Crit Chance", 3, 20, false);
    std::vector<std::pair<std::shared_ptr<Effect>, int>> casterEffects = { {critBuff, 100} };

    return std::make_shared<Skill>("Tyche's Blessing", 100, 2, TargetType::SELF, SkillType::EFFECT_SKILL, emptyEffects, casterEffects);
}

std::shared_ptr<Skill> AssassinSkillFactory::CreateActive31() {
    std::shared_ptr<CritChanceEffect> critBuff = std::make_shared<CritChanceEffect>("Tyche's Blessing II Buff", "+40% Crit Chance", 3, 40, false);
    std::vector<std::pair<std::shared_ptr<Effect>, int>> casterEffects = { {critBuff, 100} };

    return std::make_shared<Skill>("Tyche's Blessing II", 100, 2, TargetType::SELF, SkillType::EFFECT_SKILL, emptyEffects, casterEffects);
}

std::shared_ptr<Skill> AssassinSkillFactory::CreateActive3A() {
    std::shared_ptr<BlindEffect> blind = std::make_shared<BlindEffect>("Nox Aeterna Blind", "Blind -20% hit chance", 2, 20);
    std::vector<std::pair<std::shared_ptr<Effect>, int>> targetEffects = { {blind, 100} };

    return std::make_shared<Skill>("Nox Aeterna", 100, 6, TargetType::SINGLE_TARGET, SkillType::DAMAGE_SKILL, targetEffects, emptyEffects);
}

std::shared_ptr<Skill> AssassinSkillFactory::CreateActive3B() {
  std::shared_ptr<SpecialExecuteEffect> execute =  std::make_shared<SpecialExecuteEffect>(
      "Coup de Grace Effect",
      "Deal 10% max HP damage if enemy is poisoned, asleep, and vulnerable.",
      10 // 10% max HP damage
  );

  std::vector<std::pair<std::shared_ptr<Effect>, int>> targetEffects = {
      {execute, 100}
  };

  return std::make_shared<Skill>(
      "Coup de Grace",
      0,   // 0 Mana (special finisher skill)
      8,   // 8 turn cooldown
      TargetType::SINGLE_ENEMY,
      SkillType::DAMAGE_SKILL,
      targetEffects,
      emptyEffects
  );
}

std::shared_ptr<Skill> AssassinSkillFactory::CreateGodlike() {
  std::shared_ptr<ImmunityEffect> stunImmune = std::make_shared<ImmunityEffect>(
      "Aegis Orta Stun Immunity",
      "Immune to stun effects.",
      -1, // Infinite duration
      EffectTag::STUN
  );

  std::shared_ptr<ImmunityEffect> sleepImmune = std::make_shared<ImmunityEffect>(
      "Aegis Orta Sleep Immunity",
      "Immune to sleep effects.",
      -1, // Infinite duration
      EffectTag::SLEEP
  );

  std::vector<std::pair<std::shared_ptr<Effect>, int>> casterEffects = {
      {stunImmune, 100},
      {sleepImmune, 100}
  };

  return std::make_shared<Skill>(
      "Aegis Orta",
      0,
      0,
      TargetType::SELF,
      SkillType::PASSIVE_SKILL,
      emptyEffects,
      casterEffects
  );
}