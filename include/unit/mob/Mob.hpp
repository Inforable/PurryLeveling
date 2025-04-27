#ifndef _MOB_HPP
#define _MOB_HPP

#include "unit/Unit.hpp"
#include "item/Item.hpp"

#include <vector>

class Mob : public Unit
{
protected:
    int baseExpReward;
    int skillCount = 1;
    std::vector<Skill*> skills;
public:
    Mob(std::string name, int level, int baseExp);
    virtual ~Mob();
    virtual void attack(Unit *target) = 0;
    virtual void reset();
    void onDeath(Unit *killer);
    int getExpReward() const;
    Skill* getSkill(int index) const;
    virtual void castSkill(int index, Unit* target);

};

#endif
