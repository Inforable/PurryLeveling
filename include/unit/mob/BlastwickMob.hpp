#pragma once

#include "unit/mob/Mob.hpp"
#include "unit/mob/BossMob.hpp"

class BlastwickMob : public BossMob {
public:
  BlastwickMob(std::string name, int level, int baseExp);
  ~BlastwickMob();
  void whenEnraged() override;
  void setCurrentHP(int hp) override;
};