#include "unit/mob/BlastwickMob.hpp"
#include "battle/BattleManager.hpp"
#include "effect/instant/BashEffect.hpp"
#include "effect/lasting/StunEffect.hpp"
#include "effect/lasting/ImmortalityEffect.hpp"
#include <iostream>

BlastwickMob::BlastwickMob(std::string name, int level, int baseExp)
    : BossMob(name, level, baseExp, -1) 
{
    std::cout << "Boss Blastwick dipanggil" << std::endl;
    std::shared_ptr<BashEffect> effect1 = std::make_shared<BashEffect>
    (
        "Boom (Bash)", "Reduce turn count by 50",
        50
    );
    std::vector<std::pair<std::shared_ptr<Effect>,float>> targetEffect1 = {{effect1, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,float>> casterEffect1 = {};
    std::shared_ptr<Skill> skill1 = std::make_shared<Skill>("Boom", Stats(level).getMPM()*0.05, 0, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffect1, casterEffect1);
    skillList.push_back(skill1);
    skillChance.push_back(20);

    std::shared_ptr<StunEffect> effect2 = std::make_shared<StunEffect>
    (
        "Boom Shock (Stun)", "Deals 50% STR and stuns a target for 2 turn",
        2, false
    );
    std::vector<std::pair<std::shared_ptr<Effect>,float>> targetEffect2 = {{effect2, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,float>> casterEffect2 = {};
    std::shared_ptr<Skill> skill2 = std::make_shared<Skill>("Boom Shock", Stats(level).getMPM()*0.05, 0, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffect2, casterEffect2);
    skillList.push_back(skill2);
    skillChance.push_back(10);
}

BlastwickMob::~BlastwickMob() {}

void BlastwickMob::whenEnraged() {
    std::shared_ptr<ImmortalityEffect> effect1 = std::make_shared<ImmortalityEffect>
    (
        "Extravaganza (Immortality)", "Invincible to any damage",
        10, true
    );
    effect1->apply(this, this);
}

void BlastwickMob::setCurrentHP(int hp) {
    if ((hp <= 0)) {
        if (!enraged) {
            enraged = true;
            hp = 1;
            whenEnraged();
        }
    }
    currentHP = hp;
    if (isDead()) {
        if (battleManager) {
            battleManager->notifyUnitDead(this);
        }
    }
    clampHP();
}
