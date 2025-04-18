#ifndef _MOB_HPP
#define _MOB_HPP

#include "unit/Unit.hpp"
#include "item/Item.hpp"
#include <vector>

class Mob : public Unit {
protected:
  int baseExpReward;
  std::vector<Item*> lootTable;
  bool rageActive;

public:
  Mob(std::string name, int level, int baseExp);
  virtual ~Mob();

  virtual void attack(Unit* target) override;
  virtual void useSkill(Skill* skill, Unit* target) override;
  virtual void reset() override;

  int getExpReward() const;
  std::vector<Item*> getLoot() const;
  void triggerRage();
  bool isRageActive() const;
};

#endif