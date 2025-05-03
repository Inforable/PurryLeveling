#pragma once

#include "unit/mob/Mob.hpp"
#include "unit/mob/BossMob.hpp"

class FlibbertigibbetMob : public BossMob {
public:
  FlibbertigibbetMob(std::string name, int level, int baseExp);
  ~FlibbertigibbetMob();
  void whenEnraged() override;
};