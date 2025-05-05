#include "skill/skillFactory/FighterSkillFactory.hpp"
#include "memory"
#include "effect/lasting/StunEffect.hpp"
#include "effect/lasting/SlowEffect.hpp"
#include "effect/instant/DisperseEffect.hpp"
#include "effect/lasting/BlockBoostEffect.hpp"
#include "effect/lasting/TauntEffect.hpp"
#include "effect/lasting/ProtectionEffect.hpp"
#include "effect/lasting/ImmunityEffect.hpp"
#include "effect/instant/HPGainEffect.hpp"
#include "effect/lasting/RiposteEffect.hpp"

static std::vector<std::pair<std::shared_ptr<Effect>, float>> emptyEffects;

std::shared_ptr<Skill> FighterSkillFactory::CreatePassive() {
  return std::make_shared<Skill>(
    "Signature",
    "Passively increases your maximum HP by 10%.",
    0,
    0,
    TargetType::SELF,
    SkillType::PASSIVE_SKILL,
    emptyEffects,
    emptyEffects
);
}

std::shared_ptr<Skill> FighterSkillFactory::CreatePassive1() {
  return std::make_shared<Skill>(
    "Signature III",
    "Passively increases your maximum HP by 20% and block chance by 5%.",
    0,
    0,
    TargetType::SELF,
    SkillType::PASSIVE_SKILL,
    emptyEffects,
    emptyEffects
);

}

std::shared_ptr<Skill> FighterSkillFactory::CreatePassiveA() {
  return std::make_shared<Skill>(
    "Signature IV",
    "Passively increases your maximum HP by 15% and strength by 10%.",
    0,
    0,
    TargetType::SELF,
    SkillType::PASSIVE_SKILL,
    emptyEffects,
    emptyEffects
);
}

std::shared_ptr<Skill> FighterSkillFactory::CreatePassiveB() {
  return std::make_shared<Skill>(
    "Strike", 
    "Deal 120% of your strength as damage to a single enemy.",
    manaCost, 
    2, 
    TargetType::SINGLE_ENEMY, 
    SkillType::DAMAGE_SKILL, 
    emptyEffects, 
    emptyEffects
);
}


std::shared_ptr<Skill> FighterSkillFactory::CreateActive1(Character& owner) {
  int manaCost = 10 + owner.getLevel() * 5;
  return std::make_shared<Skill>(
    "Strike II", 
    "Deal 150% of your strength as damage to a single enemy.",
    manaCost, 
    2, 
    TargetType::SINGLE_ENEMY, 
    SkillType::DAMAGE_SKILL, 
    emptyEffects, 
    emptyEffects
);
}

std::shared_ptr<Skill> FighterSkillFactory::CreateActive11(Character& owner) {
  int manaCost = 50 + owner.getLevel() * 5;
  return std::make_shared<Skill>(
    "Strike II", 
    "Deal 150% of your strength as damage to a single enemy.",
    manaCost, 
    2, 
    TargetType::SINGLE_ENEMY, 
    SkillType::DAMAGE_SKILL, 
    emptyEffects, 
    emptyEffects
);
}

std::shared_ptr<Skill> FighterSkillFactory::CreateActive1A(Character& owner) {
  return std::make_shared<Skill>(
    "Exhausting Strike", 
    "Deal 180% of your strength as damage and reduce target's mana by 20%.",
    0, 
    2, 
    TargetType::SINGLE_ENEMY, 
    SkillType::DAMAGE_SKILL, 
    emptyEffects, 
    emptyEffects
);
}

std::shared_ptr<Skill> FighterSkillFactory::CreateActive1B(Character& owner) {
  int manaCost = 100 + owner.getLevel() * 10;
  auto stun = std::make_shared<StunEffect>("Imbalancing Strike", "Stuns for 2 turns", 2, false);
  std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{stun, 100}};
  return std::make_shared<Skill>(
    "Imbalancing Strike", 
    "Deal 150% of your strength as damage and stun the target for 2 turns.",
    manaCost, 
    2, 
    TargetType::SINGLE_ENEMY, 
    SkillType::DAMAGE_SKILL, 
    targetEffects, 
    emptyEffects
);
}


std::shared_ptr<Skill> FighterSkillFactory::CreateActive2(Character& owner) {
  int manaCost = 10 + owner.getLevel() * 5;
  auto slow = std::make_shared<SlowEffect>("Decimate", "Slows by 30%", 3, false, 0.7f);
  std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{slow, 100}};
  return std::make_shared<Skill>(
    "Decimate", 
    "Deal 130% of your strength as damage and slow the target by 30% for 3 turns.",
    manaCost, 
    2, 
    TargetType::SINGLE_ENEMY, 
    SkillType::DAMAGE_SKILL, 
    targetEffects, 
    emptyEffects
);
}

std::shared_ptr<Skill> FighterSkillFactory::CreateActive21(Character& owner) {
  int manaCost = 50 + owner.getLevel() * 5;
  auto slow = std::make_shared<SlowEffect>("Decimate II", "Slows by 50%", 3, false, 0.5f);
  std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{slow, 100}};
  return std::make_shared<Skill>(
    "Decimate II", 
    "Deal 150% of your strength as damage and slow the target by 50% for 3 turns.",
    manaCost, 
    2, 
    TargetType::SINGLE_ENEMY, 
    SkillType::DAMAGE_SKILL, 
    targetEffects, 
    emptyEffects
);
}

std::shared_ptr<Skill> FighterSkillFactory::CreateActive2A(Character& owner) {
  int manaCost = 100 + owner.getLevel() * 10;
  auto disperse = std::make_shared<DisperseEffect>("Last Breath", "Removes all effects", false, false);
  std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{disperse, 100}};
  return std::make_shared<Skill>(
    "Last Breath", 
    "Remove all positive effects from all enemies.",
    manaCost, 
    4, 
    TargetType::ALL_ENEMY, 
    SkillType::EFFECT_SKILL, 
    targetEffects, 
    emptyEffects
);
}

std::shared_ptr<Skill> FighterSkillFactory::CreateActive2B(Character& owner) {
  return std::make_shared<Skill>(
    "Perseverance", 
    "Deal damage that ignores 50% of the target's defense.",
    0, 
    4, 
    TargetType::SINGLE_ENEMY, 
    SkillType::DAMAGE_SKILL, 
    emptyEffects, 
    emptyEffects
);

}


std::shared_ptr<Skill> FighterSkillFactory::CreateActive3(Character& owner) {
  int manaCost = 100 + owner.getLevel() * 10;
  auto taunt = std::make_shared<TauntEffect>("Duel of the Fates", "Force enemy to target you", 2, false);
  std::vector<std::pair<std::shared_ptr<Effect>, float>> casterEffects = {{taunt, 100}};
  return std::make_shared<Skill>(
    "Duel of the Fates", 
    "Force an enemy to target you for 2 turns.",
    manaCost, 
    2, 
    TargetType::SELF, 
    SkillType::EFFECT_SKILL, 
    emptyEffects, 
    casterEffects
);
}

std::shared_ptr<Skill> FighterSkillFactory::CreateActive31(Character& owner) {
  int manaCost = 100 + owner.getLevel() * 10;
  auto taunt = std::make_shared<TauntEffect>("Duel of the Fates II", "Taunt + Block Boost", 2, false);
  auto blockBoost = std::make_shared<BlockBoostEffect>("Shield Focus", "Increase block chance by 20%", 2, false, 0.2f);
  std::vector<std::pair<std::shared_ptr<Effect>, float>> casterEffects = {
    {taunt, 100}, 
    {blockBoost, 100}
  };
  return std::make_shared<Skill>(
    "Duel of the Fates II", 
    "Force an enemy to target you and increase your block chance by 20% for 2 turns.",
    manaCost, 
    2, 
    TargetType::SELF, 
    SkillType::EFFECT_SKILL, 
    emptyEffects, 
    casterEffects
);
}

std::shared_ptr<Skill> FighterSkillFactory::CreateActive3A(Character& owner) {
  int manaCost = 100 + owner.getLevel() * 10;
  auto protect = std::make_shared<ProtectionEffect>("Iron Guard", "Reduce damage taken by 30%", 3, false, 0.7f);
  std::vector<std::pair<std::shared_ptr<Effect>, float>> casterEffects = {{protect, 100}};
  return std::make_shared<Skill>(
    "Indomitable", 
    "Reduce all damage taken by 30% for 3 turns.",
    manaCost, 
    4, 
    TargetType::SELF, 
    SkillType::EFFECT_SKILL, 
    emptyEffects, 
    casterEffects
);
}

std::shared_ptr<Skill> FighterSkillFactory::CreateActive3B(Character& owner) {
  int manaCost = 100 + owner.getLevel() * 10;
  auto heal = std::make_shared<HPGainEffect>("Deathless", "Heal 100% INT", 100, true);
  auto immunity = std::make_shared<ImmunityEffect>("Stunproof", "Immune to stun", 3, EffectTag::STUN);
  std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{heal, 100}, {immunity, 100}};
  return std::make_shared<Skill>(
    "Deathless", 
    "Heal an ally for 100% of your intelligence and grant immunity to stun for 3 turns.",
    manaCost, 
    4, 
    TargetType::SINGLE_ALLY, 
    SkillType::EFFECT_SKILL, 
    targetEffects, 
    emptyEffects
);
}

std::shared_ptr<Skill> FighterSkillFactory::CreateGodlike() {
  auto riposte = std::make_shared<RiposteEffect>("Riposte", "Slows attacker on hit", -1);
  auto immune = std::make_shared<ImmunityEffect>("Slowproof", "Immune to slow", -1, EffectTag::SLOW);
  std::vector<std::pair<std::shared_ptr<Effect>, float>> casterEffects = {{riposte, 100}, {immune, 100}};
  return std::make_shared<Skill>(
    "Riposte", 
    "Permanently gain immunity to slow effects and automatically slow attackers who hit you.",
    0, 
    0, 
    TargetType::SELF, 
    SkillType::EFFECT_SKILL, 
    emptyEffects, 
    casterEffects
);
}
