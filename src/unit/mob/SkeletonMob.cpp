#include "unit/mob/SkeletonMob.hpp"
#include "util/RandomHelper.hpp"
#include "battle/BattleManager.hpp"
#include "effect/lasting/VulnerableEffect.hpp"
#include <iostream>

SkeletonMob::SkeletonMob(const std::string& name, int level, int baseExp) : Mob(name, level, baseExp){
    std::cout << "Skeleton dipanggil" << std::endl;
    std::shared_ptr<VulnerableEffect> effect = std::make_shared<VulnerableEffect>("Bone Shard", "Deals 100% STR and leaves a target vulnerable (takes 50% more damage), lasts 2 turn"
    , 3, false, 0.5);
    std::vector<std::pair<std::shared_ptr<Effect>,int>> targetEffect = {{effect, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,int>> casterEffect = {};
    std::shared_ptr<Skill> skill = std::make_shared<Skill>("Bone Shard", 10, 0, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffect, casterEffect);
    skillList.push_back(skill);
    skillChance.push_back(40);
}

SkeletonMob::~SkeletonMob() {
    // for (auto skill : skillList) {
    //     delete skill;
    // }
}


// bool SkeletonMob::onTurnStart() {
//     bool takeTurn = Unit::onTurnStart();
//     float action_choice = RandomUtil::getFloat(0,100);
//     if (action_choice < 40) {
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
//     } else {
//         // Gunakan attack (60% chance)
//         auto enemies = this->getPlayerUnits();
//         if (!enemies.empty()) {
//             int target_index = RandomUtil::getInt(0, enemies.size() - 1);
//             Unit* target = enemies[target_index];
//             this->attack(target);
//         }
//     }
// }

