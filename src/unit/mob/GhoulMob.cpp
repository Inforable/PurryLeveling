#include "unit/mob/GhoulMob.hpp"
#include "util/RandomHelper.hpp"
#include "effect/lasting/StunEffect.hpp"
#include <iostream>



GhoulMob::GhoulMob(const std::string& name, int level, int baseExp) : Mob(name, level, baseExp){
    std::cout << "Undead dipanggil" << std::endl;
    std::shared_ptr<StunEffect> effect1 = std::make_shared<StunEffect>
    (
        "Starry Night (Stun)", "Deals 50% damage and stuns a target for 2 turn",
        2, false
    );
    std::vector<std::pair<std::shared_ptr<Effect>,int>> targetEffect = {{effect1, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,int>> casterEffect = {};
    std::shared_ptr<Skill> skill = std::make_shared<Skill>("Starry Night", 10, 0, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffect, casterEffect);
    skillList.push_back(skill);
}

GhoulMob::~GhoulMob() {
    // for (auto skill : skillList) {
    //     delete skill;
    // }
}


void GhoulMob::onTurnStart() {
    float action_choice = RandomUtil::getFloat(0,100);
    if ((action_choice < 35)) {
        // Gunakan skill pertama (35% chance)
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

void GhoulMob::attack(Unit* target) {
    std::cout << "SERANG!!" << std::endl;
    int damage = getEffectiveStats().getSTR() * 2; // Example damage calculation
    int a = target->onDamageTaken(this, damage);
    std::cout << name << " attacks " << target->getName()
              << " for " << a << " damage!" << std::endl;

}