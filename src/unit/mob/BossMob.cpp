#include "unit/mob/BossMob.hpp"
#include <iostream>
#include <cstdlib> // for rand()

BossMob::BossMob(std::string name, int level, int baseExp)
    : Mob(name, level, baseExp) {}

BossMob::~BossMob() {}

void BossMob::checkPhase() {
  if (!enraged && getCurrentHP() < getMaxHP() / 2) {
    enraged = true;
    whenEnraged();
  }
}

void BossMob::attack(Unit* target) {
  // checkPhase(); // Periksa apakah harus masuk mode marah

  // int totalSkills = getSkillCount();
  // if (totalSkills == 0) {
  //     std::cerr << "[BossMob] No skills to cast!\n";
  //     return;
  // }

  // // Cast 2 skill, bisa random atau teratur
  // int idx1 = rand() % totalSkills;
  // int idx2 = rand() % totalSkills;

  // while (totalSkills > 1 && idx2 == idx1) {
  //     idx2 = rand() % totalSkills; // pastikan tidak sama
  // }

  // castSkill(idx1, target);
  // castSkill(idx2, target);
}

bool BossMob::isEnraged() const {
  return enraged;
}
