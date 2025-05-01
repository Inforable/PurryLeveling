#pragma once

#include "unit/mob/Mob.hpp"
#include "unit/mob/BossMob.hpp"

#define BOSS_MAX_SKILLS 2

class BlastwickMob : public BossMob {
public:
  BlastwickMob(std::string name, int level, int baseExp);
  ~BlastwickMob();
  void whenEnraged() override;
  void onTurnStart() override;
  void setCurrentHP(int hp) override;
};