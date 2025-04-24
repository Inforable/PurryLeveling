#ifndef _MOB_HPP
#define _MOB_HPP

#include "unit/Unit.hpp"
#include "item/Item.hpp"
#include "gui/Animation.hpp"

#include <vector>

class CommonMob : public Unit
{
protected:
    int baseExpReward;
    std::vector<Item *> lootTable;
    bool rageActive;

    Animation idleAnim;

public:
    CommonMob(std::string name, int level, int baseExp);
    virtual ~CommonMob();

    virtual void attack(Unit *target) override;
    virtual void reset() override;

    int getExpReward() const;
    std::vector<Item *> getLoot() const;
    void triggerRage();
    bool isRageActive() const;
};

#endif