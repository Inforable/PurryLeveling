#ifndef _BOSS_MOB_HPP
#define _BOSS_MOB_HPP

#include "unit/mob/Mob.hpp"

#define BOSS_MAX_SKILLS 2

class BossMob : public Mob {
protected:
  bool enraged = false;

public:
  BossMob(std::string name, int level, int baseExp);
  virtual ~BossMob();

  virtual void attack(Unit* target) override;   // Double cast
  virtual void checkPhase();                    // Cek HP untuk enraged mode
  virtual void whenEnraged() = 0;
  void onDamageTaken() override;

  bool isEnraged() const;
};

#endif