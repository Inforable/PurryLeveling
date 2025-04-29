#ifndef _MOB_HPP
#define _MOB_HPP

#include "unit/Unit.hpp"
#include "item/Item.hpp"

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
    virtual void attack(Unit *target) = 0;
    void onDeath(Unit *killer);
    virtual void onTurnStart() override;
    int getExpReward() const;
    std::shared_ptr<Skill> getSkill(int index) const;

};

#endif
