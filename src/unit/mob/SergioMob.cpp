#include "unit/mob/SergioMob.hpp"
#include "battle/BattleManager.hpp"
#include "effect/instant/HPStealEffect.hpp"
#include <iostream>
#include <cstdlib> // for rand()

SergioMob::SergioMob(std::string name, int level, int baseExp)
    : BossMob(name, level, baseExp, 30) 
{
    std::cout << "Boss Sergi dipanggil" << std::endl;
    std::shared_ptr<HPStealEffect> effect = std::make_shared<HPStealEffect>
    (
        "Pinot Noir (HP Steal)", "Deals 50% INT, converts 100% damage dealt to HP Heal",
        0.5, 1, false, false
    );
    std::vector<std::pair<std::shared_ptr<Effect>,int>> targetEffect = {{effect, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,int>> casterEffect = {};
    std::shared_ptr<Skill> skill = std::make_shared<Skill>("Pinot Noir", 10, Stats(level).getMPM()*0.1, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffect, casterEffect);
    skillList.push_back(skill);
}

SergioMob::~SergioMob() {}

void SergioMob::whenEnraged() {
    action_number = 39.99; //selalu pakai skill
}

void SergioMob::onTurnStart() {
    battleManager->notifyTurnStart(this);
    float action_choice = RandomUtil::getFloat(0,action_number);
    if (action_choice < 20) {
        // Gunakan skill pertama (40% chance)
        auto skill = skillList.at(0);
        std::cout << "TargetType skill: " << static_cast<int>(skill->getTargetType()) << std::endl;
        if (skill->getTargetType() == TargetType::SINGLE_ENEMY) {
            auto enemies = this->getPlayerUnits();
            if (!enemies.empty()) {
                int target_index = RandomUtil::getInt(0, enemies.size() - 1);
                Unit* target = enemies[target_index];
                this->useSkill(skill->getName(), { target });
            }
        }
    } else if (action_choice <= 100) {
        auto skill = skillList.at(0);
        std::cout << "TargetType skill: " << static_cast<int>(skill->getTargetType()) << std::endl;
        if (skill->getTargetType() == TargetType::SINGLE_ENEMY) {
            auto enemies = this->getPlayerUnits();
            if (!enemies.empty()) {
                int target_index = RandomUtil::getInt(0, enemies.size() - 1);
                Unit* target = enemies[target_index];
                this->useSkill(skill->getName(), { target });
            }
        } 
    }
    else {
        // Gunakan attack (60% chance)
        auto enemies = this->getPlayerUnits();
        if (!enemies.empty()) {
            int target_index = RandomUtil::getInt(0, enemies.size() - 1);
            Unit* target = enemies[target_index];
            this->attack(target);
        }
    }
}

