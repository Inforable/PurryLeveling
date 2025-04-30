#include "unit/mob/UndeadMob.hpp"
#include "util/RandomHelper.hpp"
#include "effect/lasting/DecayEffect.hpp"
#include "effect/lasting/PoisonEffect.hpp"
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
    std::vector<std::pair<std::shared_ptr<Effect>,int>> targetEffect = {{effect1, 100}, {effect2, 100}};
    std::vector<std::pair<std::shared_ptr<Effect>,int>> casterEffect = {};
    std::shared_ptr<Skill> skill = std::make_shared<Skill>("Memento Mori", 10, 0, TargetType::SINGLE_ENEMY, SkillType::DAMAGE_SKILL, targetEffect, casterEffect);
    skillList.push_back(skill);
}

UndeadMob::~UndeadMob() {
    // for (auto skill : skillList) {
    //     delete skill;
    // }
}


void UndeadMob::onTurnStart() {
    float action_choice = RandomUtil::getFloat(0,100);
    if (!(action_choice < 20)) {
        // Gunakan skill pertama (20% chance)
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

void UndeadMob::attack(Unit* target) {
    std::cout << "SERANG!!" << std::endl;
    int damage = getEffectiveStats().getSTR() * 2; // Example damage calculation
    int a = target->onDamageTaken(this, damage);
    std::cout << name << " attacks " << target->getName()
              << " for " << a << " damage!" << std::endl;

}