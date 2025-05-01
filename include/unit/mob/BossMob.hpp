#ifndef _BOSS_MOB_HPP
#define _BOSS_MOB_HPP

#include "unit/mob/Mob.hpp"

#define BOSS_MAX_SKILLS 2

class BossMob : public Mob {
protected:
  bool enraged = false;
  float rageThreshold; //0-1, % hp ngaktifin rage

public:
  BossMob(std::string name, int level, int baseExp, float rageThreshold);
  virtual ~BossMob();

  // virtual void attack(Unit* target) override;   // Double cast
  virtual void checkPhase();                    // Cek HP untuk enraged mode
  virtual void whenEnraged() = 0;
  virtual void onTurnStart() override = 0;
  int onDamageTaken(Unit* caster, int damage) override;

  bool isEnraged() const;
};

#endif