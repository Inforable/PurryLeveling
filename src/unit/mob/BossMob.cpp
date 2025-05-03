#include "unit/mob/BossMob.hpp"
#include "battle/BattleManager.hpp"
#include <iostream>
#include <cstdlib> // for rand()

BossMob::BossMob(std::string name, int level, int baseExp, float threshold)
    : Mob(name, level, baseExp), rageThreshold(threshold) {
      skillCount = 2;
}
BossMob::~BossMob() {}

void BossMob::checkPhase() {
  if (!enraged && getCurrentHP() < getMaxHP()*rageThreshold) {
    enraged = true;
    whenEnraged();
  }
}

int BossMob::onDamageTaken(Unit* caster, int damage, bool isPhysical) {
  damage = dodgeAttempt(damage);
  for (auto& [name, eff] : activeEffects) {
    std::cout << eff->getName() << std::endl;
    damage = eff->onDamageTaken(caster, this, damage, true);
  }
  if (currentHP - damage < rageThreshold*this->getMaxHP()) {
    enraged = true;
    whenEnraged();
  }
  setCurrentHP(currentHP - damage);
  battleManager->notifyDamageDealt(damage, this);
  return damage;
}

// void BossMob::attack(Unit* target) {
//   // checkPhase(); // Periksa apakah harus masuk mode marah

//   // int totalSkills = getSkillCount();
//   // if (totalSkills == 0) {
//   //     std::cerr << "[BossMob] No skills to cast!\n";
//   //     return;
//   // }

//   // // Cast 2 skill, bisa random atau teratur
//   // int idx1 = rand() % totalSkills;
//   // int idx2 = rand() % totalSkills;

//   // while (totalSkills > 1 && idx2 == idx1) {
//   //     idx2 = rand() % totalSkills; // pastikan tidak sama
//   // }

//   // castSkill(idx1, target);
//   // castSkill(idx2, target);
// }

bool BossMob::isEnraged() const {
  return enraged;
}
