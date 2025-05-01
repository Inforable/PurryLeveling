#include "unit/mob/BlastwickMob.hpp"
#include "battle/BattleManager.hpp"
#include "effect/instant/BashEffect.hpp"
#include "effect/lasting/StunEffect.hpp"
#include "effect/lasting/ImmortalityEffect.hpp"
#include <iostream>
#include <cstdlib> // for rand()

BlastwickMob::BlastwickMob(std::string name, int level, int baseExp)
    : BossMob(name, level, baseExp, -1) 
{
    std::cout << "Boss Blastwick dipanggil" << std::endl;
    std::shared_ptr<BashEffect> effect1 = std::make_shared<BashEffect>
    (
        "Boom (Bash)", "Reduce turn count by 50",
        50
    );
    std::vector<std::pair<std::shared_ptr<Effect>,int>> targetEffect1 = {{effect1, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,int>> casterEffect1 = {};
    std::shared_ptr<Skill> skill1 = std::make_shared<Skill>("Boom", Stats(level).getMPM()*0.05, 0, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffect1, casterEffect1);
    skillList.push_back(skill1);

    std::shared_ptr<StunEffect> effect2 = std::make_shared<StunEffect>
    (
        "Boom Shock (Stun)", "Deals 50% STR and stuns a target for 2 turn",
        2, false
    );
    std::vector<std::pair<std::shared_ptr<Effect>,int>> targetEffect2 = {{effect2, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,int>> casterEffect2 = {};
    std::shared_ptr<Skill> skill2 = std::make_shared<Skill>("Boom Shock", Stats(level).getMPM()*0.05, 0, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffect2, casterEffect2);
    skillList.push_back(skill2);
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

void BlastwickMob::onTurnStart() {
    battleManager->notifyTurnStart(this);
    float action_choice = RandomUtil::getFloat(0,100);
    std::cout << "action_choice " << action_choice << std::endl;
    if (action_choice < 30) {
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
    } else if (action_choice < 40) {
        auto skill = skillList.at(1);
        std::cout << "TargetType skill: " << static_cast<int>(skill->getTargetType()) << std::endl;
        if (skill->getTargetType() == TargetType::SINGLE_ENEMY) {
            auto enemies = this->getPlayerUnits();
            if (!enemies.empty()) {
                int target_index = RandomUtil::getInt(0, enemies.size() - 1);
                Unit* target = enemies[target_index];
                this->useSkill(skill->getName(), { target });
            }
        } 
    }
    else {
        // Gunakan attack (60% chance)
        auto enemies = this->getPlayerUnits();
        if (!enemies.empty()) {
            int target_index = RandomUtil::getInt(0, enemies.size() - 1);
            Unit* target = enemies[target_index];
            this->attack(target);
        }
    }
}

void BlastwickMob::setCurrentHP(int hp) {
    std::cout << std::endl <<"INI PUNYA BLASTWICK" << std::endl;
    std::cout << hp << std::endl;
    if (enraged) std::cout << "enraged kok" << std::endl;
    if (!enraged) std::cout << "gak enraged" << std::endl;
    if ((hp <= 0)) {
        if (!enraged){    
            std::cout<<"masuk sini bang" << std::endl;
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
