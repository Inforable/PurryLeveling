#include "unit/mob/Mob.hpp"

class SkeletonMob : public Mob {
public:
    SkeletonMob(const std::string& name, int level, int baseExp);
    SkeletonMob();
    ~SkeletonMob();

    void onTurnStart() override;
    void attack(Unit* target) override;
    
};