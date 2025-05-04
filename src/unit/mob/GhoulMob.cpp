#include "unit/mob/GhoulMob.hpp"
#include "util/RandomHelper.hpp"
#include "effect/lasting/StunEffect.hpp"
#include "battle/BattleManager.hpp"
#include <iostream>



GhoulMob::GhoulMob(const std::string& name, int level, int baseExp) : Mob(name, level, baseExp){
    std::cout << "Undead dipanggil" << std::endl;
    std::shared_ptr<StunEffect> effect1 = std::make_shared<StunEffect>
    (
        "Starry Night (Stun)", "Deals 50% damage and stuns a target for 2 turn", 2, false
    );
    std::vector<std::pair<std::shared_ptr<Effect>,float>> targetEffect = {{effect1, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,float>> casterEffect = {};
    std::shared_ptr<Skill> skill = std::make_shared<Skill>("Starry Night", 10, 0, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffect, casterEffect);
    skillList.push_back(skill);
    skillChance.push_back(35);
}

GhoulMob::~GhoulMob() {
}

