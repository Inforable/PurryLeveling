#ifndef _BOSS_MOB_HPP
#define _BOSS_MOB_HPP

#include "mob/SkillCasterMob.hpp"

#define BOSS_MAX_SKILLS 6

class BossMob : public SkillCasterMob {
protected:
  bool enraged = false;

public:
  BossMob(std::string name, int level, int baseExp);
  virtual ~BossMob();

  virtual void attack(Unit* target) override;   // Double cast
  virtual void checkPhase();                    // Cek HP untuk enraged mode
  virtual void whenEnraged() = 0;

  bool isEnraged() const;
};

#endif