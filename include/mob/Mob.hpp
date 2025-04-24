#ifndef _MOB_HPP
#define _MOB_HPP

#include "unit/Unit.hpp"
#include "item/Item.hpp"

#include <vector>

class Mob : public Unit
{
protected:
    int baseExpReward;

public:
    Mob(std::string name, int level, int baseExp);
    virtual ~Mob();

    virtual void attack(Unit *target) = 0;  // PURE VIRTUAL
    virtual void reset() = 0;              // PURE VIRTUAL
    virtual void onDeath(Unit *killer);

    int getExpReward() const;
};

#endif