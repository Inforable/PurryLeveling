#include "unit/mob/Mob.hpp"
#include "battle/BattleManager.hpp"
#include <iostream>

Mob::Mob(std::string name, int level, int baseExp)
    : Unit(name, level, Tag::ENEMY), baseExpReward(baseExp) {}

Mob::~Mob() {}

int Mob::getExpReward() const {
    return baseExpReward;
}

void Mob::onDeath(Unit* killer) {
    battleManager->notifyUnitDead(this);
}

bool Mob::onTurnStart() {
    if (!Unit::onTurnStart()) return false;
    // Roll untuk memilih apakah akan memakai skill
    float roll = RandomUtil::getFloat(0, action_number);
    // std::cout << "Roll" << roll << std::endl;
    float cumulative = 0.0f;

    int i;
    for (i = 0; i < skillCount; i++) {
        float chance = skillChance.at(i);
        auto& skill = skillList.at(i);
        cumulative += chance;
        if (roll <= cumulative && this->getCurrentMana() >= skill->getManaCost()) {
            switch (skill->getTargetType()) {


                case TargetType::SINGLE_ENEMY: {
                    auto enemies = this->getPlayerUnits();
                    if (!enemies.empty()) {
                        int idx = RandomUtil::getInt(0, enemies.size() - 1);
                        
                        return this->useSkill(skill->getName(), { enemies[idx] });
                        // return true;
                    }
                    break;
                }


                case TargetType::ALL_ENEMY: {
                    auto enemies = this->getPlayerUnits();
                    if (!enemies.empty()) {
                        if (this->useSkill(skill->getName(), enemies));
                        // return true;
                    }
                    break;
                }


                case TargetType::SINGLE_ALLY: {
                    auto allies = this->battleManager->getMobUnits();
                    if (!allies.empty()) {
                        int idx = RandomUtil::getInt(0, allies.size() - 1);
                        if (this->useSkill(skill->getName(), { allies[idx] })) return true;
                        // return true;
                    }
                    break;
                }


                case TargetType::ALL_ALLY: {
                    auto allies = this->battleManager->getMobUnits();
                    if (!allies.empty()) {
                        int idx = RandomUtil::getInt(0, allies.size() - 1);
                        if (this->useSkill(skill->getName(), { allies[idx] })) return true;
                        // return true;
                    }
                    break;
                }


                case TargetType::SELF: {
                    if (this->useSkill(skill->getName(), { this })) return true;
                    // return true;
                }


                default:
                    break;
            }
        }
    }

    auto enemies = this->getPlayerUnits();
    if (!enemies.empty()) {
        int idx = RandomUtil::getInt(0, enemies.size() - 1);
        this->attack(enemies[idx]);
    }

    return true;
}

void Mob::attack(Unit* target) {
    battleManager->notifyBasicAttack(this, target);
    int damage = getEffectiveStats().getSTR();
    damage = target->onDamageTaken(this, damage, true);
}