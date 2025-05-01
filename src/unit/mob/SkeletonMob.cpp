#include "unit/mob/SkeletonMob.hpp"
#include "util/RandomHelper.hpp"
#include "battle/BattleManager.hpp"
#include "effect/lasting/VulnerableEffect.hpp"
#include <iostream>

SkeletonMob::SkeletonMob(const std::string& name, int level, int baseExp) : Mob(name, level, baseExp){
    std::cout << "Skeleton dipanggil" << std::endl;
    std::shared_ptr<VulnerableEffect> effect = std::make_shared<VulnerableEffect>("Bone Shard", "Deals 100% STR and leaves a target vulnerable (takes 50% more damage), lasts 2 turn"
    , 3, false, 0.5);
    std::vector<std::pair<std::shared_ptr<Effect>,float>> targetEffect = {{effect, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,float>> casterEffect = {};
    std::shared_ptr<Skill> skill = std::make_shared<Skill>("Bone Shard", 10, 0, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffect, casterEffect);
    skillList.push_back(skill);
    skillChance.push_back(40);
}

SkeletonMob::~SkeletonMob() {
}


