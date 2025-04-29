#include "unit/mob/SkeletonMob.hpp"
#include <iostream>

SkeletonMob::SkeletonMob(const std::string& name, int level, int baseExp) : Mob(name, level, baseExp){
    std::cout << "Skeleton dipanggil" << std::endl;
    Skill skill("Bone Shard", 10, 0, TargetType::SINGLE_TARGET, SkillType::DAMAGE_SKILL,
        { }, { });
    skills.push_back(&skill);
}

SkeletonMob::~SkeletonMob() {
}

void SkeletonMob::attack(Unit* target) {
    std::cout << "SERANG!!" << std::endl;
    int damage = getEffectiveStats().getSTR() * 2; // Example damage calculation
    std::cout << name << " attacks " << target->getName()
              << " for " << damage << " damage!" << std::endl;
    int a = target->onDamageTaken(this, damage);
}
