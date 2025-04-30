#ifndef MOBCHAMBER_HPP
#define MOBCHAMBER_HPP
#include <vector>
// #include "Mob.hpp" 

#include "Chamber.hpp"

class MobChamber : public Chamber {
    protected:
    // std::vector<Mob> mobs;
    
    public:
    // Constructor
    MobChamber();
    MobChamber(int branchID);

    MobChamber(bool up, bool down, bool right, bool left, int branchID = -1, bool isExit = false);

    // Destructor
    ~MobChamber();

    void visitChamber();
};
#endif // MOBCHAMBER_HPP