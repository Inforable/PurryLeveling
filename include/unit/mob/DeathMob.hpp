#pragma once

#include "unit/mob/Mob.hpp"
#include "unit/mob/BossMob.hpp"

#define BOSS_MAX_SKILLS 2

class DeathMob : public BossMob {
public:
  DeathMob(std::string name, int level, int baseExp);
  ~DeathMob();
  void whenEnraged() override;
};