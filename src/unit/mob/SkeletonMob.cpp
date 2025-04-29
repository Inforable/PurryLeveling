#include "unit/mob/SkeletonMob.hpp"
#include "util/RandomHelper.hpp"
#include "effect/lasting/VulnerableEffect.hpp"
#include <iostream>

SkeletonMob::SkeletonMob(const std::string& name, int level, int baseExp) : Mob(name, level, baseExp){
    std::cout << "Skeleton dipanggil" << std::endl;
    std::shared_ptr<VulnerableEffect> effect = std::make_shared<VulnerableEffect>("Bone Shard", "Deals 100% STR and leaves a target vulnerable (takes 50% more damage), lasts 2 turn"
    , 3, false, 0.3);
    std::vector<std::pair<std::shared_ptr<Effect>,int>> targetEffect = {{effect, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,int>> casterEffect = {};
    std::shared_ptr<Skill> skill = std::make_shared<Skill>("Bone Shard", 10, 0, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffect, casterEffect);
    skillList.push_back(skill);
}

SkeletonMob::~SkeletonMob() {
    // for (auto skill : skillList) {
    //     delete skill;
    // }
}


void SkeletonMob::onTurnStart() {
    float action_choice = RandomUtil::getFloat(0,100);
    if (!(action_choice < 0)) {
        // Gunakan skill pertama (40% chance)
        auto skill = skillList.at(0);
        std::cout << "TargetType skill: " << static_cast<int>(skill->getTargetType()) << std::endl;
        if (skill->getTargetType() == TargetType::SINGLE_ENEMY) {
            auto enemies = this->getPlayerUnits();
            if (!enemies.empty()) {
                int target_index = RandomUtil::getInt(0, enemies.size() - 1);
                std::cout << target_index << std::endl;
                Unit* target = enemies[target_index];
                if (target == nullptr) {
                    std::cerr << "ERROR: Target is null!" << std::endl;
                    return;
                }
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

void SkeletonMob::attack(Unit* target) {
    std::cout << "SERANG!!" << std::endl;
    int damage = getEffectiveStats().getSTR() * 2; // Example damage calculation
    int a = target->onDamageTaken(this, damage);
    std::cout << name << " attacks " << target->getName()
              << " for " << a << " damage!" << std::endl;

}