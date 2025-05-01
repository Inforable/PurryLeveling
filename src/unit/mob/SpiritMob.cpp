#include "unit/mob/SpiritMob.hpp"
#include "util/RandomHelper.hpp"
#include "battle/BattleManager.hpp"
#include "effect/lasting/WeakenEffect.hpp"
#include "effect/instant/DisperseEffect.hpp"
#include <iostream>

SpiritMob::SpiritMob(const std::string& name, int level, int baseExp) : Mob(name, level, baseExp){
    std::cout << "Spirit dipanggil" << std::endl;
    
    std::shared_ptr<WeakenEffect> effect1 = std::make_shared<WeakenEffect>
    (
        "Sheer Heart Attack (Weaken)", "Weaken (deals 50% less damage) for lasts 2 turn"
        , 2, false, 0.5
    );
    std::shared_ptr<DisperseEffect> effect2 = std::make_shared<DisperseEffect>
    (
        "Sheer Heart Attack (Disperse)", "Remove all enemy buff", false, false
    );
    
    std::vector<std::pair<std::shared_ptr<Effect>,int>> targetEffect = {{effect1, 100}, {effect2, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,int>> casterEffect = {};
    
    std::shared_ptr<Skill> skill = std::make_shared<Skill>
    (
        "Sheer Heart Attack", 10, 0, 
        TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, 
        targetEffect, casterEffect
    );
    skillList.push_back(skill);
    skillChance.push_back(20);
}

SpiritMob::~SpiritMob() {
    // for (auto skill : skillList) {
    //     delete skill;
    // }
}


bool SpiritMob::onTurnStart() {
    battleManager->notifyTurnStart(this);
    float action_choice = RandomUtil::getFloat(0,100);
    if (action_choice < 100) {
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
    } else {
        // Gunakan attack (60% chance)
        auto enemies = this->getPlayerUnits();
        if (!enemies.empty()) {
            int target_index = RandomUtil::getInt(0, enemies.size() - 1);
            Unit* target = enemies[target_index];
            this->attack(target);
        }
    }
}

