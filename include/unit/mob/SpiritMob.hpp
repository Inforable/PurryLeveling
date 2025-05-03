#include "unit/mob/Mob.hpp"

class SpiritMob : public Mob {
public:
    SpiritMob(const std::string& name, int level, int baseExp);
    SpiritMob();
    ~SpiritMob();

    bool onTurnStart() override;
    
};