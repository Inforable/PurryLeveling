#include "unit/mob/SkeletonMob.hpp"
#include "util/RandomHelper.hpp"
#include "effect/lasting/VulnerableEffect.hpp"
#include <iostream>

SkeletonMob::SkeletonMob(const std::string& name, int level, int baseExp) : Mob(name, level, baseExp){
    std::cout << "Skeleton dipanggil" << std::endl;
    VulnerableEffect* effect = new VulnerableEffect("Bone Shard", "Deals 100% STR and leaves a target vulnerable (takes 50% more damage), lasts 2 turn"
    , 3, false, 0.3);
    Skill* skill = new Skill("Bone Shard", 10, 0, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, {{effect, 100}}, {});
    skillList.push_back(skill);
}

SkeletonMob::~SkeletonMob() {
    for (auto skill : skillList) {
        delete skill;
    }
}


void SkeletonMob::onTurnStart() {
    float action_choice = RandomUtil::getFloat(0,100);
    if (!(action_choice < 0)) {
        std::cout << "MENGGUNAKAN SKILL" << std::endl;
        // Gunakan skill pertama (40% chance)
        auto skill = skillList.at(0);
        std::cout << "TargetType skill: " << static_cast<int>(skill->getTargetType()) << std::endl;
        std::cout << "MENGGUNAKAN SKILL PERTAMA" << std::endl;
        if (skill->getTargetType() == TargetType::SINGLE_ENEMY) {
            std::cout << "MEMILIH TARGET" << std::endl;
            auto enemies = this->getPlayerUnits();
            if (!enemies.empty()) {
                std::cout << "MEMILIH TARGET ACAK" << std::endl;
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