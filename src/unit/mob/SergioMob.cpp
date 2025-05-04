#include "unit/mob/SergioMob.hpp"
#include "battle/BattleManager.hpp"
#include "effect/instant/HPStealEffect.hpp"
#include "effect/instant/MPStealEffect.hpp"
#include <iostream>
#include <cstdlib> // for rand()

SergioMob::SergioMob(std::string name, int level, int baseExp)
    : BossMob(name, level, baseExp, 100) 
{
    std::cout << "Boss Sergio dipanggil" << std::endl;
    std::shared_ptr<HPStealEffect> effect1 = std::make_shared<HPStealEffect>
    (
        "Pinot Noir (HP Steal)", "Deals 50% INT, converts 100% damage dealt to HP Heal",
        0.5, 1, false, false
    );
    std::vector<std::pair<std::shared_ptr<Effect>,float>> targetEffect1 = {{effect1, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,float>> casterEffect1 = {};
    std::shared_ptr<Skill> skill1 = std::make_shared<Skill>("Pinot Noir", Stats(level).getMPM()*0.1, 0, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffect1, casterEffect1);
    skillList.push_back(skill1);
    skillChance.push_back(20);

    std::shared_ptr<MPStealEffect> effect2 = std::make_shared<MPStealEffect>
    (
        "Pinot Grigio (MP Steal)", "Reduce a target's MP by 100% INT, converts 100% MP reduced to MP Heal",
        1, false
    );
    std::vector<std::pair<std::shared_ptr<Effect>,float>> targetEffect2 = {{effect2, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,float>> casterEffect2 = {};
    std::shared_ptr<Skill> skill2 = std::make_shared<Skill>("Pinot Grigio", Stats(level).getMPM()*0.1, 0, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffect2, casterEffect2);
    skillList.push_back(skill2);
    skillChance.push_back(5);
}

SergioMob::~SergioMob() {}

void SergioMob::whenEnraged() {
    action_number = 25; //selalu pakai skill
}

