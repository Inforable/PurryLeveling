#include "unit/mob/Mob.hpp"

class UndeadMob : public Mob {
public:
    UndeadMob(const std::string& name, int level, int baseExp);
    UndeadMob();
    ~UndeadMob();

    void onTurnStart() override;
    void attack(Unit* target) override;
    
};