#include "unit/mob/Mob.hpp"

class GhoulMob : public Mob {
public:
    GhoulMob(const std::string& name, int level, int baseExp);
    GhoulMob();
    ~GhoulMob();

    void onTurnStart() override;
    void attack(Unit* target) override;
    
};