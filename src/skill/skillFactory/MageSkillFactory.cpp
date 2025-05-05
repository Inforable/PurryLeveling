// #include "skill/skillFactory/MageSkillFactory.hpp"
// #include "effect/lasting/BurnEffect.hpp"
// #include "effect/lasting/WeakenEffect.hpp"
// #include "effect/lasting/DaybreakEffect.hpp"
// #include "effect/lasting/SlowEffect.hpp"
// #include "effect/lasting/StunEffect.hpp"
// #include "effect/instant/MPDamageEffect.hpp"
// #include "unit/character/Character.hpp"
// #include "effect/instant/HPGainEffect.hpp"
// #include "effect/instant/DisperseEffect.hpp"
// #include "effect/lasting/ManaEfficiencyEffect.hpp"
// #include "effect/lasting/INTBoostEffect.hpp"
// #include "memory"
// #include <vector>

// static std::vector<std::pair<std::shared_ptr<Effect>, float>> emptyEffects;

// std::shared_ptr<Skill> MageSkillFactory::CreatePassive() {
//   auto birdsong = std::make_shared<ManaEfficiencyEffect>(0.05);
//   std::vector<std::pair<std::shared_ptr<Effect>, float>> casterEffects = {{birdsong, 100}};
//   return std::make_shared<Skill>("Birdsong", 0, 0, TargetType::SELF, SkillType::PASSIVE_SKILL, emptyEffects, casterEffects);
// }

// std::shared_ptr<Skill> MageSkillFactory::CreatePassive1() {
//   auto birdsong = std::make_shared<ManaEfficiencyEffect>(0.2);
//   std::vector<std::pair<std::shared_ptr<Effect>, float>> casterEffects = {{birdsong, 100}};
//   return std::make_shared<Skill>("Birdsong II", 0, 0, TargetType::SELF, SkillType::PASSIVE_SKILL, emptyEffects, casterEffects);
// }

// std::shared_ptr<Skill> MageSkillFactory::CreatePassiveA() {
//   auto birdsong = std::make_shared<ManaEfficiencyEffect>(0.75);
//   std::vector<std::pair<std::shared_ptr<Effect>, float>> casterEffects = {{birdsong, 100}};
//   return std::make_shared<Skill>("Birdsong III", 0, 0, TargetType::SELF, SkillType::PASSIVE_SKILL, emptyEffects, casterEffects);
// }

// std::shared_ptr<Skill> MageSkillFactory::CreatePassiveB() {
//   auto daybreak = std::make_shared<DaybreakEffect>();
//   std::vector<std::pair<std::shared_ptr<Effect>, float>> casterEffects = {{daybreak, 100}};
//   return std::make_shared<Skill>("Eclipse", 0, 0, TargetType::SELF, SkillType::PASSIVE_SKILL, emptyEffects, casterEffects);
// }

// std::shared_ptr<Skill> MageSkillFactory::CreateActive1(Character& owner) {
//   return std::make_shared<Skill>("Fireball", 10 + owner.getLevel()*5, 2, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, emptyEffects, emptyEffects, false, 1.5);
// }

// std::shared_ptr<Skill> MageSkillFactory::CreateActive11(Character& owner) {
//   return std::make_shared<Skill>("Fireball II", 10 + owner.getLevel()*5, 2, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, emptyEffects, emptyEffects, false, 2);
// }

// std::shared_ptr<Skill> MageSkillFactory::CreateActive1A(Character& owner) {
//   auto burn = std::make_shared<BurnEffect>("Fireball III (Burn)", "Reduces 3% Max HP each turn for 3 turn", 3, false, false, 0.03f);
//   std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{burn, 100}};
//   return std::make_shared<Skill>("Burn", 300+owner.getLevel()*10, 3, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffects, emptyEffects, false, 2);
// }

// std::shared_ptr<Skill> MageSkillFactory::CreateActive1B(Character& owner) {
//   auto damage = std::make_shared<MPDamageEffect>("Manaburst (MP Damage)", "Deals 80% current MP as damage", 0.8);
//   std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{damage, 100}};
//   return std::make_shared<Skill>("Manaburst", 0, 3, TargetType::SINGLE_ENEMY, SkillType::EFFECT_SKILL, targetEffects, emptyEffects);
// }


// std::shared_ptr<Skill> MageSkillFactory::CreateActive2(Character& owner){
//     auto slow = std::make_shared<SlowEffect>("Ice Shard (Slow)", "Slowed by 10% for 2 turn",2,false, 0.1);
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{slow, 100}};
//     return std::make_shared<Skill>("Ice Shard", 10 + owner.getLevel()*10, 2, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffects, emptyEffects, false, 0.5);  
// }

// std::shared_ptr<Skill> MageSkillFactory::CreateActive21(Character& owner){
//     auto slow = std::make_shared<SlowEffect>("Ice Shard II (Slow)", "Slowed by 20% for 2 turn",2,false, 0.2);
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{slow, 100}};
//     return std::make_shared<Skill>("Ice Shard II", 10 + owner.getLevel()*5, 3, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffects, emptyEffects, false, 0.5);  
// }

// std::shared_ptr<Skill> MageSkillFactory::CreateActive2A(Character& owner){
//     auto slow = std::make_shared<SlowEffect>("Ice Shard III (Slow)", "Slowed by 50% for 2 turn", 2, false, 0.5);
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{slow, 100}};
//     return std::make_shared<Skill>("Ice Shard III", 300 + owner.getLevel()*10, 3, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffects, emptyEffects, false, 0.5);  
// }

// std::shared_ptr<Skill> MageSkillFactory::CreateActive2B(Character& owner){
//     auto stun = std::make_shared<StunEffect>("Absolute Zero (Stun)", "Stunned for 3 turn", 3, false);
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{stun, 100}};
//     return std::make_shared<Skill>("Ice Shard III", 300 + owner.getLevel()*10, 3, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffects, emptyEffects, false, 0.5);  
// }

// std::shared_ptr<Skill> MageSkillFactory::CreateActive3(Character& owner){
//     auto heal = std::make_shared<HPGainEffect>("Salvation (Heal)", "Heals by 50% INT", 0.5, false);
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{heal, 100}};
//     return std::make_shared<Skill>("Salvation", 10 + owner.getLevel()*10, 3, TargetType::SINGLE_ALLY, SkillType::EFFECT_SKILL, targetEffects, emptyEffects);  
// }

// std::shared_ptr<Skill> MageSkillFactory::CreateActive31(Character& owner){
//     auto heal = std::make_shared<HPGainEffect>("Salvation (Heal)", "Heals by 75% INT", 0.5, false);
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{heal, 100}};
//     return std::make_shared<Skill>("Salvation II", 10 + owner.getLevel()*10, 3, TargetType::SINGLE_ALLY, SkillType::EFFECT_SKILL, targetEffects, emptyEffects);  
// }

// std::shared_ptr<Skill> MageSkillFactory::CreateActive3A(Character& owner){
//     auto heal = std::make_shared<HPGainEffect>("Salvation (Heal)", "Heals by 50% MAX HP", 0.5, true);
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{heal, 100}};
//     return std::make_shared<Skill>("Salvation III", 300 + owner.getLevel()*10, 5, TargetType::SINGLE_ALLY, SkillType::EFFECT_SKILL, targetEffects, emptyEffects);  
// }
// std::shared_ptr<Skill> MageSkillFactory::CreateActive3B(Character& owner){
//     auto purify = std::make_shared<DisperseEffect>("Blessing of Dawn (Purify)", "Remove all negative effects", false, true);
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{purify, 100}};
//     return std::make_shared<Skill>("Blessing of Dawn", 300 + owner.getLevel()*10, 5, TargetType::SINGLE_ALLY, SkillType::EFFECT_SKILL, targetEffects, emptyEffects);  
// }


// std::shared_ptr<Skill> MageSkillFactory::CreateGodlike(){
//   auto enlightened = std::make_shared<INTBoostEffect>();
//   std::vector<std::pair<std::shared_ptr<Effect>, float>> casterEffects = {{enlightened, 100}};
//   return std::make_shared<Skill>("Enlightened", 0, 0, TargetType::SELF, SkillType::PASSIVE_SKILL, emptyEffects, casterEffects);
// }