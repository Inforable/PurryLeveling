// #include "skill/skillFactory/MageSkillFactory.hpp"
// #include "effect/lasting/EnlightenedEffect.hpp"
// #include "effect/lasting/PoisonEffect.hpp"
// #include "effect/lasting/WeakenEffect.hpp"
// #include "effect/lasting/SlowEffect.hpp"
// #include "effect/lasting/StunEffect.hpp"
// #include "memory"

// static std::vector<std::pair<std::shared_ptr<Effect>, float>> emptyEffects;

// std::shared_ptr<Skill> MageSkillFactory::CreatePassive() {
//   auto enlightened = std::make_shared<EnlightenedEffect>("Enlightened", "After 6 turns, gain 15% MP per turn", 6, 15);
//   std::vector<std::pair<std::shared_ptr<Effect>, float>> casterEffects = {{enlightened, 100}};
//   return std::make_shared<Skill>("Enlightened", 0, 0, TargetType::SELF, SkillType::PASSIVE_SKILL, emptyEffects, casterEffects);
// }

// std::shared_ptr<Skill> MageSkillFactory::CreatePassive1() {
//   auto enlightened = std::make_shared<EnlightenedEffect>("Enlightened I", "After 4 turns, gain 25% MP per turn", 4, 25);
//   std::vector<std::pair<std::shared_ptr<Effect>, float>> casterEffects = {{enlightened, 100}};
//   return std::make_shared<Skill>("Enlightened I", 0, 0, TargetType::SELF, SkillType::PASSIVE_SKILL, emptyEffects, casterEffects);
// }

// std::shared_ptr<Skill> MageSkillFactory::CreatePassiveA() {
//   auto daybreak = std::make_shared<DaybreakEffect>();
//   std::vector<std::pair<std::shared_ptr<Effect>, float>> casterEffects = {{daybreak, 100}};
//   return std::make_shared<Skill>("Daybreak", 0, 0, TargetType::SELF, SkillType::PASSIVE_SKILL, emptyEffects, casterEffects);
// }

// std::shared_ptr<Skill> MageSkillFactory::CreatePassiveB() {
//   auto nightfall = std::make_shared<NightfallEffect>();
//   std::vector<std::pair<std::shared_ptr<Effect>, float>> casterEffects = {{nightfall, 100}};
//   return std::make_shared<Skill>("Nightfall", 0, 0, TargetType::SELF, SkillType::PASSIVE_SKILL, emptyEffects, casterEffects);
// }

// std::shared_ptr<Skill> MageSkillFactory::CreateActive1() {
//   auto stun = std::make_shared<StunEffect>("Crescent Cast Stun", "Stun target for 1 turn", 1, false);
//   std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{stun, 100}};
//   return std::make_shared<Skill>("Crescent Cast", 40, 2, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffects, emptyEffects);
// }

// std::shared_ptr<Skill> MageSkillFactory::CreateActive11() {
//   auto slow = std::make_shared<SlowEffect>("Crescent Cast II Slow", "40% chance to slow 80%", 2, false, 0.8f);
//   std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{slow, 40}};
//   return std::make_shared<Skill>("Crescent Cast II", 50, 2, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffects, emptyEffects);
// }

// std::shared_ptr<Skill> MageSkillFactory::CreateActive1A() {
//   auto poison = std::make_shared<PoisonEffect>("Poisoning", "60% chance to poison for 2 turns", 2, false, false, 0.05f);
//   std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{poison, 60}};
//   return std::make_shared<Skill>("Poisoning", 45, 2, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffects, emptyEffects);
// }

// std::shared_ptr<Skill> MageSkillFactory::CreateActive1B() {
//   auto weaken = std::make_shared<WeakenEffect>("Gifts Ungiven Debuff", "Weaken target for 2 turns", 2, false, 0.15f);
//   std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{weaken, 100}};
//   return std::make_shared<Skill>("Gifts Ungiven", 50, 2, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffects, emptyEffects);
// }


// std::shared_ptr<Skill> MageSkillFactory::CreateActive2(){

// }

// std::shared_ptr<Skill> MageSkillFactory::CreateActive21(){

// }

// std::shared_ptr<Skill> MageSkillFactory::CreateActive2A(){

// }

// std::shared_ptr<Skill> MageSkillFactory::CreateActive2B(){

// }


// std::shared_ptr<Skill> MageSkillFactory::CreateActive3(){

// }

// std::shared_ptr<Skill> MageSkillFactory::CreateActive31(){

// }

// std::shared_ptr<Skill> MageSkillFactory::CreateActive3A(){

// }

// std::shared_ptr<Skill> MageSkillFactory::CreateActive3B(){

// }


// std::shared_ptr<Skill> MageSkillFactory::CreateGodlike(){

// }
