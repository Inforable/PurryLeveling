#include "skill/skillFactory/AssassinSkillFactory.hpp"
#include "memory"
#include "effect/lasting/CritChanceEffect.hpp"
#include "effect/lasting/PoisonEffect.hpp"
#include "effect/lasting/SleepEffect.hpp"
#include "effect/lasting/VulnerableEffect.hpp"

static std::vector<std::pair<Effect*, int>> emptyEffects;

Skill* AssassinSkillFactory::CreatePassive(Assassin& owner) {
  CritChanceEffect* critEffect = new CritChanceEffect(
    "Athena's Insight",        // Effect Name
    "+10% Crit Chance",        // Description
    -1,                        // Duration (infinite)
    false,                     // isPhysical
    true,                      // isBuff
    10,                        // +10% crit chance
    false                      // isStackable
  );

  // Buat vector casterEffect
  std::vector<std::pair<Effect*, int>> casterEffects;
  casterEffects.push_back({critEffect, 100});

  Skill* skill = new Skill(
    "Athena's Insight",        // Skill name
    0,                         // Mana Cost
    0,                         // Cooldown
    TargetType::SELF,           // Target Type
    SkillType::PASSIVE_SKILL,   // Skill Type
    emptyEffects,              // Target Effects
    casterEffects               // Caster Effects
  );

  return skill;
}

Skill* AssassinSkillFactory::CreatePassive1(Assassin& owner){
  CritChanceEffect* critEffect = new CritChanceEffect(
    "Athena's Insight II",    // Effect Name
    "+15% Crit Chance",            // Description
    -1,                            // Duration (infinite)
    false,                         // isPhysical
    true,                          // isBuff
    15,                            // +10% crit chance
    false                          // isStackable
  );

  // Buat vector casterEffect
  std::vector<std::pair<Effect*, int>> casterEffects;
  casterEffects.push_back({critEffect, 100});

  Skill* skill = new Skill(
    "Athena's Insight II",        // Skill name
    0,                            // Mana Cost
    0,                            // Cooldown
    TargetType::SELF,             // Target Type
    SkillType::PASSIVE_SKILL,     // Skill Type
    emptyEffects,                // Target Effects
    casterEffects                 // Caster Effects
  );

  return skill;
}

Skill* AssassinSkillFactory::CreatePassiveA(Assassin& owner){
  CritChanceEffect* critEffect = new CritChanceEffect(
    "Athena's Insight III",    // Effect Name
    "+20% Crit Chance",            // Description
    -1,                            // Duration (infinite)
    false,                         // isPhysical
    true,                          // isBuff
    20,                            // +20% crit chance
    false                          // isStackable
  );

  // Buat vector casterEffect
  std::vector<std::pair<Effect*, int>> casterEffects;
  casterEffects.push_back({critEffect, 100});

  Skill* skill = new Skill(
    "Athena's Insight III",        // Skill name
    0,                            // Mana Cost
    0,                            // Cooldown
    TargetType::SELF,             // Target Type
    SkillType::PASSIVE_SKILL,     // Skill Type
    emptyEffects,                // Target Effects
    casterEffects                 // Caster Effects
  );

  return skill;
}

Skill* AssassinSkillFactory::CreatePassiveB(Assassin& owner){
  CritChanceEffect* critEffect = new CritChanceEffect(
    "Athena's Scout",             // Effect Name
    "+6% Crit Chance per turn",    // Description
    -1,                            // Duration (infinite)
    false,                         // isPhysical
    true,                          // isBuff
    6,                            // +6% crit chance
    true                          // isStackable
  );

  // Buat vector casterEffect
  std::vector<std::pair<Effect*, int>> casterEffects;
  casterEffects.push_back({critEffect, 100});

  Skill* skill = new Skill(
    "Athena's Scout",        // Skill name
    0,                            // Mana Cost
    0,                            // Cooldown
    TargetType::SELF,             // Target Type
    SkillType::PASSIVE_SKILL,     // Skill Type
    emptyEffects,                // Target Effects
    casterEffects                 // Caster Effects
  );

  return skill;
}


Skill* AssassinSkillFactory::CreateActive1() {
  // Viper's Kiss: Poison 25% STR
  PoisonEffect* poison = new PoisonEffect("Viper's Kiss Poison", "Poison 25% STR", 3, false, false, false, 0.25);

  std::vector<std::pair<Effect*, int>> targetEffects;
  targetEffects.push_back({poison, 100});

  std::vector<std::pair<Effect*, int>> casterEffects; // kosong

  Skill* skill = new Skill(
    "Viper's Kiss",
    10,                        // Mana cost (10 + level*5 di battle nanti)
    2,                         // Cooldown
    TargetType::SINGLE_ENEMY,
    SkillType::EFFECT_SKILL,
    targetEffects,
    casterEffects
  );

  return skill;
}

Skill* AssassinSkillFactory::CreateActive11() {
  // Viper's Kiss II: Poison 40% STR
  PoisonEffect* poison = new PoisonEffect("Viper's Kiss II Poison", "Poison 40% STR", 3, false, false, false, 0.4);

  std::vector<std::pair<Effect*, int>> targetEffects;
  targetEffects.push_back({poison, 100});

  std::vector<std::pair<Effect*, int>> casterEffects; // kosong

  Skill* skill = new Skill(
    "Viper's Kiss II",
    50,                       // Mana cost (50 + level*5 nanti)
    2,
    TargetType::SINGLE_ENEMY,
    SkillType::EFFECT_SKILL,
    targetEffects,
    casterEffects
  );

  return skill;
}

Skill* AssassinSkillFactory::CreateActive1A() {
  // Slumberfang A: Sleep + Vulnerable + 15% Poison chance
  SleepEffect* sleep = new SleepEffect("Slumberfang Sleep", "Sleep for 3 turns", 3, false, false, false);
  VulnerableEffect* vulnerable = new VulnerableEffect("Slumberfang Vulnerable", "+25% damage received", 3, false, false, false, 0.25);
  PoisonEffect* poison = new PoisonEffect("Slumberfang Poison", "Poison 40% STR", 3, true, false, false, 0.4);

  std::vector<std::pair<Effect*, int>> targetEffects;
  targetEffects.push_back({sleep, 100});
  targetEffects.push_back({vulnerable, 100});
  targetEffects.push_back({poison, 15}); // hanya 15% chance apply poison

  std::vector<std::pair<Effect*, int>> casterEffects; // kosong

  Skill* skill = new Skill(
    "Slumberfang A",
    100,                       // Mana cost (100 + level*10)
    2,
    TargetType::SINGLE_ENEMY,
    SkillType::EFFECT_SKILL,
    targetEffects,
    casterEffects
  );

  return skill;
}

Skill* AssassinSkillFactory::CreateActive1B() {
  // Slumberfang B: Sleep + Poison + 15% Vulnerable chance
  SleepEffect* sleep = new SleepEffect("Slumberfang Sleep", "Sleep for 3 turns", 3, false, false, false);
  PoisonEffect* poison = new PoisonEffect("Slumberfang Poison", "Poison 40% STR", 3, true, false, false, 0.4);
  VulnerableEffect* vulnerable = new VulnerableEffect("Slumberfang Vulnerable", "+25% damage received", 3, false, false, false, 0.25);

  std::vector<std::pair<Effect*, int>> targetEffects;
  targetEffects.push_back({sleep, 100});
  targetEffects.push_back({poison, 100});
  targetEffects.push_back({vulnerable, 15}); // 15% chance apply vulnerable

  std::vector<std::pair<Effect*, int>> casterEffects; // kosong

  Skill* skill = new Skill(
    "Slumberfang B",
    100,                       // Mana cost (100 + level*10)
    2,
    TargetType::SINGLE_ENEMY,
    SkillType::EFFECT_SKILL,
    targetEffects,
    casterEffects
  );

  return skill;
}


Skill* AssassinSkillFactory::CreateActive2(){

}

Skill* AssassinSkillFactory::CreateActive21(){

}

Skill* AssassinSkillFactory::CreateActive2A(){

}

Skill* AssassinSkillFactory::CreateActive2B(){

}


Skill* AssassinSkillFactory::CreateActive3(){

}

Skill* AssassinSkillFactory::CreateActive31(){

}

Skill* AssassinSkillFactory::CreateActive3A(){

}

Skill* AssassinSkillFactory::CreateActive3B(){

}


Skill* AssassinSkillFactory::CreateGodlike(){

}
