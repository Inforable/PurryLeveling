#include "unit/mob/DeathMob.hpp"
#include "battle/BattleManager.hpp"
#include "effect/lasting/SleepEffect.hpp"
#include "effect/lasting/SpeedUpEffect.hpp"
#include "effect/lasting/PoisonEffect.hpp"
#include "effect/lasting/DoomEffect.hpp"
#include "effect/instant/HPStealEffect.hpp"
#include <iostream>
#include <cstdlib> // for rand()

DeathMob::DeathMob(std::string name, int level, int baseExp)
    : BossMob(name, level, baseExp, -1) 
{
    std::cout << "Boss Death dipanggil" << std::endl;
    std::shared_ptr<SleepEffect> effect1 = std::make_shared<SleepEffect>
    (
        "Death Being Shy (Sleep)", "Sleep for 3 turn", 2, false, false
    );
    std::shared_ptr<SpeedUpEffect> effect2 = std::make_shared<SpeedUpEffect>
    (
        "Death Being Shy (Speed Up)", "Speed up by 200% for 2 turn",
        -0.7, false, false, 2
    );
    std::vector<std::pair<std::shared_ptr<Effect>,int>> targetEffect1 = {{effect1, 100}, {effect2, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,int>> casterEffect1 = {};
    std::shared_ptr<Skill> skill1 = std::make_shared<Skill>("Death Being Shy", Stats(level).getMPM()*0.05, 0, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffect1, casterEffect1);
    skillList.push_back(skill1);
    skillChance.push_back(1000);
    std::shared_ptr<SleepEffect> effect3 = std::make_shared<SleepEffect>
    (
        "Black Plague (Poison)", "Poisoned by 50% INT for 3 turn", 3, false, false
    );
    std::vector<std::pair<std::shared_ptr<Effect>,int>> targetEffect2 = {{effect3, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,int>> casterEffect2 = {};
    std::shared_ptr<Skill> skill2 = std::make_shared<Skill>("Black Plague", Stats(level).getMPM()*0.05, 0, TargetType::ALL_ENEMY, SkillType::EFFECT_SKILL, targetEffect2, casterEffect2);
    skillList.push_back(skill2);
    skillChance.push_back(10);
}

DeathMob::~DeathMob() {}

void DeathMob::whenEnraged() {
    std::shared_ptr<DoomEffect> effect1 = std::make_shared<DoomEffect>
    (
        "Death Parade (Doom)", "Instant Death in 5 turn", 5, true
    );
    auto enemies = this->getPlayerUnits();
    for (auto enemy : enemies) {
        effect1->apply(this, enemy);
    }
}

// bool DeathMob::onTurnStart() {
//     battleManager->notifyTurnStart(this);
//     float action_choice = RandomUtil::getFloat(0,100);
//     std::cout << "action_choice " << action_choice << std::endl;
//     if (action_choice < 30) {
//         // Gunakan skill pertama (40% chance)
//         auto skill = skillList.at(0);
//         std::cout << "TargetType skill: " << static_cast<int>(skill->getTargetType()) << std::endl;
//         if (skill->getTargetType() == TargetType::SINGLE_ENEMY) {
//             auto enemies = this->getPlayerUnits();
//             if (!enemies.empty()) {
//                 int target_index = RandomUtil::getInt(0, enemies.size() - 1);
//                 Unit* target = enemies[target_index];
//                 this->useSkill(skill->getName(), { target });
//             }
//         }
//     } else if (action_choice < 40) {
//         auto skill = skillList.at(1);
//         std::cout << "TargetType skill: " << static_cast<int>(skill->getTargetType()) << std::endl;
//         if (skill->getTargetType() == TargetType::SINGLE_ENEMY) {
//             auto enemies = this->getPlayerUnits();
//             if (!enemies.empty()) {
//                 int target_index = RandomUtil::getInt(0, enemies.size() - 1);
//                 Unit* target = enemies[target_index];
//                 this->useSkill(skill->getName(), { target });
//             }
//         } 
//     }
//     else {
//         // Gunakan attack (60% chance)
//         auto enemies = this->getPlayerUnits();
//         if (!enemies.empty()) {
//             int target_index = RandomUtil::getInt(0, enemies.size() - 1);
//             Unit* target = enemies[target_index];
//             this->attack(target);
//         }
//     }
// }
