#pragma once

#include "unit/Unit.hpp"
#include "item/Item.hpp"
#include "util/RandomHelper.hpp"

#include <vector>
#include <memory>

class Mob : public Unit
{
protected:
    float action_number = 100;
    int baseExpReward;
    int skillCount = 1;
    std::vector<std::pair<std::shared_ptr<Skill>,float>> skills; //their skill and its chance
public:
    Mob(std::string name, int level, int baseExp);
    virtual ~Mob();
    virtual void attack(Unit *target);
    void onDeath(Unit *killer);
    bool onTurnStart();
    int getExpReward() const;

};
