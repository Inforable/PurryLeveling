#ifndef _MOB_HPP
#define _MOB_HPP

#include "unit/Unit.hpp"
#include "item/Item.hpp"
#include "util/RandomHelper.hpp"

#include <vector>
#include <memory>

class Mob : public Unit
{
protected:
    int baseExpReward;
    int skillCount = 1;
    std::vector<std::shared_ptr<Skill>> skills;
public:
    Mob(std::string name, int level, int baseExp);
    virtual ~Mob();
    virtual void attack(Unit *target);
    void onDeath(Unit *killer);
    virtual void onTurnStart() = 0;
    int getExpReward() const;

};

#endif
