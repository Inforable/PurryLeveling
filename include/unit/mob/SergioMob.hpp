#pragma once

#include "unit/mob/Mob.hpp"
#include "unit/mob/BossMob.hpp"

#define BOSS_MAX_SKILLS 2

class SergioMob : public BossMob {
protected:
  bool enraged = false;
  float rageThreshold; //0-1, % hp ngaktifin rage
  float action_number = 100;

public:
  SergioMob(std::string name, int level, int baseExp);
  ~SergioMob();
  void whenEnraged();
  void onTurnStart();
};