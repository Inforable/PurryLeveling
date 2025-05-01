#include "unit/mob/SergioMob.hpp"
#include "battle/BattleManager.hpp"
#include "effect/instant/HPStealEffect.hpp"
#include "effect/instant/MPStealEffect.hpp"
#include <iostream>
#include <cstdlib> // for rand()

SergioMob::SergioMob(std::string name, int level, int baseExp)
    : BossMob(name, level, baseExp, 30) 
{
    std::cout << "Boss Sergio dipanggil" << std::endl;
    std::shared_ptr<HPStealEffect> effect1 = std::make_shared<HPStealEffect>
    (
        "Pinot Noir (HP Steal)", "Deals 50% INT, converts 100% damage dealt to HP Heal",
        0.5, 1, false, false
    );
    std::vector<std::pair<std::shared_ptr<Effect>,int>> targetEffect1 = {{effect1, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,int>> casterEffect1 = {};
    std::shared_ptr<Skill> skill1 = std::make_shared<Skill>("Pinot Noir", Stats(level).getMPM()*0.1, 0, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffect1, casterEffect1);
    skillList.push_back(skill1);
    skillChance.push_back(20);

    std::shared_ptr<MPStealEffect> effect2 = std::make_shared<MPStealEffect>
    (
        "Pinot Grigio (MP Steal)", "Reduce a target's MP by 100% INT, converts 100% MP reduced to MP Heal",
        1, false
    );
    std::vector<std::pair<std::shared_ptr<Effect>,int>> targetEffect2 = {{effect2, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,int>> casterEffect2 = {};
    std::shared_ptr<Skill> skill2 = std::make_shared<Skill>("Pinot Grigio", Stats(level).getMPM()*0.1, 0, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffect2, casterEffect2);
    skillList.push_back(skill2);
    skillChance.push_back(5);
}

SergioMob::~SergioMob() {}

void SergioMob::whenEnraged() {
    action_number = 39.99; //selalu pakai skill
}

// bool SergioMob::onTurnStart() {
//     bool takeTurn = Unit::onTurnStart();
//     if (!takeTurn) return false;
//     float action_choice = RandomUtil::getFloat(0,action_number);
//     if (action_choice < 20) {
//         // Gunakan skill pertama (40% chance)
//         auto skill = skillList.at(0);
//         if (skill->getTargetType() == TargetType::SINGLE_ENEMY) {
//             auto enemies = this->getPlayerUnits();
//             if (!enemies.empty()) {
//                 int target_index = RandomUtil::getInt(0, enemies.size() - 1);
//                 Unit* target = enemies[target_index];
//                 this->useSkill(skill->getName(), { target });
//             }
//         }
//     } else if (action_choice <= 25) {
//         auto skill = skillList.at(1);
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
//         auto enemies = this->getPlayerUnits();
//         if (!enemies.empty()) {
//             int target_index = RandomUtil::getInt(0, enemies.size() - 1);
//             Unit* target = enemies[target_index];
//             this->attack(target);
//         }
//     }
//     return true;
// }

