#include "unit/mob/UndeadMob.hpp"
#include "util/RandomHelper.hpp"
#include "effect/lasting/DecayEffect.hpp"
#include "effect/lasting/PoisonEffect.hpp"
#include "battle/BattleManager.hpp"
#include <iostream>

UndeadMob::UndeadMob(const std::string& name, int level, int baseExp) : Mob(name, level, baseExp){
    std::cout << "Undead dipanggil" << std::endl;
    std::shared_ptr<DecayEffect> effect1 = std::make_shared<DecayEffect>
    (
        "Memento Mori (Decay)", "Decayed (cannot heal), lasts 3 turn",
        3, false, 1
    );
    std::shared_ptr<PoisonEffect> effect2 = std::make_shared<PoisonEffect>
    (
        "Memento Mori (Poison)", "Poisoned (takes 10% INT damage per turn), lasts 3 turn", 3, false, false, 0.1
    );
    std::vector<std::pair<std::shared_ptr<Effect>,float>> targetEffect = {{effect1, 100}, {effect2, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,float>> casterEffect = {};
    std::shared_ptr<Skill> skill = std::make_shared<Skill>("Memento Mori", 10, 0, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffect, casterEffect);
    skillList.push_back(skill);
    skillChance.push_back(20);
}

UndeadMob::~UndeadMob() {
}
