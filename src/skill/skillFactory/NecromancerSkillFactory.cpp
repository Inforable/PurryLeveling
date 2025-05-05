// #include "skill/skillFactory/NecromancerSkillFactory.hpp"
// #include "effect/lasting/TotemEffect.hpp"
// #include "effect/lasting/MisdirectionEffect.hpp"
// #include "effect/instant/SummonEffect.hpp"
// #include "effect/instant/HPStealEffect.hpp"
// #include "effect/instant/MPStealEffect.hpp"
// #include "unit/character/Character.hpp"
// #include "effect/lasting/CurseEffect.hpp"
// #include "unit/character/Necromancer.hpp"
// #include "effect/lasting/DecayCurseEffect.hpp"
// #include "effect/lasting/DoomCurseEffect.hpp"
// #include "effect/instant/HPGainEffect.hpp"
// #include "effect/lasting/INTBoostEffect.hpp"
// #include "effect/instant/ResurrectionEffect.hpp"
// #include "memory"



// static std::vector<std::pair<std::shared_ptr<Effect>, float>> emptyEffects;

// std::shared_ptr<Skill> NecromancerSkillFactory::CreatePassive(){

// }

// std::shared_ptr<Skill> NecromancerSkillFactory::CreatePassive1(){

// }

// std::shared_ptr<Skill> NecromancerSkillFactory::CreatePassiveA(){

// }

// std::shared_ptr<Skill> NecromancerSkillFactory::CreatePassiveB(){

// }


// std::shared_ptr<Skill> NecromancerSkillFactory::CreateActive1(Character& owner){
//     auto steal = std::make_shared<HPStealEffect>("Leech (HP Steal)", "Deals 80% INT magic damage, heals self by 50% of damage dealt", 0.8, 0.5, false, false);
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{steal, 100}};
//     return std::make_shared<Skill>("Leech", 10+owner.getLevel()*5, 2, TargetType::SINGLE_ENEMY, SkillType::PASSIVE_SKILL, targetEffects, emptyEffects, false);
// }

// std::shared_ptr<Skill> NecromancerSkillFactory::CreateActive11(Character& owner){
//     auto steal = std::make_shared<HPStealEffect>("Leech II(HP Steal)", "Deals 150% INT magic damage, heals self by 50% of damage dealt", 1.5, 0.5, false, false);
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{steal, 100}};
//     return std::make_shared<Skill>("Leech II", 10+owner.getLevel()*5, 2, TargetType::SINGLE_ENEMY, SkillType::PASSIVE_SKILL, targetEffects, emptyEffects, false);
// }

// std::shared_ptr<Skill> NecromancerSkillFactory::CreateActive1A(Character& owner){
//     auto steal1 = std::make_shared<HPStealEffect>("Leech III (HP Steal)", "Deals 150% INT magic damage, heals self by 50% of damage dealt", 1.5, 0.5, false, false);
//     auto steal2 = std::make_shared<MPStealEffect>("Leech III (MP Steal)", "Deals 150% INT magic damage, heals self by 50% of damage dealt", 1.5, false);
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{steal1, 100}, {steal2, 100}};
//     return std::make_shared<Skill>("Leech III", 50+owner.getLevel()*10, 3, TargetType::SINGLE_ENEMY, SkillType::PASSIVE_SKILL, targetEffects, emptyEffects, false);
// }

// std::shared_ptr<Skill> NecromancerSkillFactory::CreateActive1B(Character& owner){
//     Necromancer& necro = static_cast<Necromancer&>(owner);
//     auto taunt = std::make_shared<MisdirectionEffect>(necro.getSummon());
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{taunt, 100}};
//     return std::make_shared<Skill>("Misdirection", 100+owner.getLevel()*10, 4, TargetType::ALL_ALLY, SkillType::PASSIVE_SKILL, targetEffects, emptyEffects, false);
// }

// std::shared_ptr<Skill> NecromancerSkillFactory::CreateActive2(Character& owner){
//     auto curse = std::make_shared<CurseEffect>(2);
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{curse, 100}};
//     return std::make_shared<Skill>("Curse", 10+owner.getLevel()*5, 2, TargetType::MINION, SkillType::EFFECT_SKILL, targetEffects, emptyEffects, false);
// }

// std::shared_ptr<Skill> NecromancerSkillFactory::CreateActive21(Character& owner){
//     auto curse = std::make_shared<CurseEffect>(3);
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{curse, 100}};
//     return std::make_shared<Skill>("Curse II", 50+owner.getLevel()*5, 2, TargetType::MINION, SkillType::EFFECT_SKILL, targetEffects, emptyEffects, false);
// }

// std::shared_ptr<Skill> NecromancerSkillFactory::CreateActive2A(Character& owner){
//     auto curse = std::make_shared<DecayCurseEffect>();
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{curse, 100}};
//     return std::make_shared<Skill>("Decay Curse", 100+owner.getLevel()*10, 4, TargetType::MINION, SkillType::EFFECT_SKILL, targetEffects, emptyEffects, false);
// }


// std::shared_ptr<Skill> NecromancerSkillFactory::CreateActive2B(Character& owner){
//     auto curse = std::make_shared<DoomCurseEffect>();
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{curse, 100}};
//     return std::make_shared<Skill>("Doom Curse", 100+owner.getLevel()*10, 5, TargetType::MINION, SkillType::EFFECT_SKILL, targetEffects, emptyEffects, false);
// }


// std::shared_ptr<Skill> NecromancerSkillFactory::CreateActive3(Character& owner){
//     auto heal = std::make_shared<HPGainEffect>("Minion Heal", "Heals minion by 50% INT", 0.5, false);
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{heal, 100}};
//     return std::make_shared<Skill>("Foil", 10+owner.getLevel()*10, 3, TargetType::MINION, SkillType::EFFECT_SKILL, targetEffects, emptyEffects, false);
// }

// std::shared_ptr<Skill> NecromancerSkillFactory::CreateActive31(Character& owner){
//     auto heal = std::make_shared<HPGainEffect>("Minion Heal", "Heals minion by 100% INT", 1, false);
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{heal, 100}};
//     return std::make_shared<Skill>("Foil", 10+owner.getLevel()*10, 3, TargetType::MINION, SkillType::EFFECT_SKILL, targetEffects, emptyEffects, false);
// }

// std::shared_ptr<Skill> NecromancerSkillFactory::CreateActive3A(Character& owner){
//     auto totem = std::make_shared<TotemEffect>();
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{totem, 100}};
//     return std::make_shared<Skill>("Plot Armor", 100+owner.getLevel()*10, 3, TargetType::SINGLE_ALLY, SkillType::EFFECT_SKILL, targetEffects, emptyEffects, false);
// }

// std::shared_ptr<Skill> NecromancerSkillFactory::CreateActive3B(Character& owner){
//     auto totem = std::make_shared<ResurrectionEffect>();
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> targetEffects = {{totem, 100}};
//     return std::make_shared<Skill>("The Show Must Go On", 100+owner.getLevel()*10, 3, TargetType::DEAD_ALLY, SkillType::EFFECT_SKILL, targetEffects, emptyEffects, false);
// }

// std::shared_ptr<Skill> NecromancerSkillFactory::CreateGodlike(){
//     auto enlightened = std::make_shared<INTBoostEffect>();
//     std::vector<std::pair<std::shared_ptr<Effect>, float>> casterEffects = {{enlightened, 100}};
//     return std::make_shared<Skill>("Enlightened", 0, 0, TargetType::SELF, SkillType::PASSIVE_SKILL, emptyEffects, casterEffects);
// }