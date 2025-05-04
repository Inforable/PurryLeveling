#include "unit/mob/FlibbertigibbetMob.hpp"
#include "battle/BattleManager.hpp"
#include "effect/lasting/SlowEffect.hpp"
#include "effect/instant/DisperseEffect.hpp"
#include "effect/lasting/DodgeUpEffect.hpp"
#include <iostream>
#include <cstdlib> // for rand()

FlibbertigibbetMob::FlibbertigibbetMob(std::string name, int level, int baseExp)
    : BossMob(name, level, baseExp, 100) 
{
    std::cout << "Boss Flibbertigibbet dipanggil" << std::endl;
    std::shared_ptr<SlowEffect> effect1 = std::make_shared<SlowEffect>
    (
        "Hyperconsciousness (Slow)", "Slows a target by 30%",
        2, false, 0.3
    );
    std::shared_ptr<DisperseEffect> effect2 = std::make_shared<DisperseEffect>
    (
        "Hyperconsciousness (Purify)", "Remove all debuff",
        false, true
    );
    std::vector<std::pair<std::shared_ptr<Effect>,float>> targetEffect1 = {{effect1, 100}, {effect2, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,float>> casterEffect1 = {};
    std::shared_ptr<Skill> skill1 = std::make_shared<Skill>("Hyperconsciousness", Stats(level).getMPM()*0.05, 0, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffect1, casterEffect1);
    skillList.push_back(skill1);
    skillChance.push_back(30);

    std::shared_ptr<DisperseEffect> effect3 = std::make_shared<DisperseEffect>
    (
        "Trypanosomiasis (Disperse)", "Remove all buff", false, false
    );
    std::vector<std::pair<std::shared_ptr<Effect>,float>> targetEffect2 = {{effect2, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,float>> casterEffect2 = {};
    std::shared_ptr<Skill> skill2 = std::make_shared<Skill>("Trypanosomiasis", Stats(level).getMPM()*0.05, 0, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffect2, casterEffect2);
    skillList.push_back(skill2);
    skillChance.push_back(30);
}

FlibbertigibbetMob::~FlibbertigibbetMob() {}

void FlibbertigibbetMob::whenEnraged() {
    std::cout<< "MASUK SINI MASEH" << std::endl;
    std::shared_ptr<DodgeUpEffect> effect1 = std::make_shared<DodgeUpEffect>
    (
        10, 70
    );
    effect1->apply(this, this);
}