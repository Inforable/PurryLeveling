#ifndef MOBCHAMBER_HPP
#define MOBCHAMBER_HPP
#include <vector>
// #include "Mob.hpp" 

#include "Chamber.hpp"

class MobChamber : public Chamber {
    private:
    // std::vector<Mob> mobs;
    
    public:
    // Constructor
    MobChamber();

    MobChamber(bool up, bool down, bool right, bool left);

    // Destructor
    ~MobChamber();

    void visitChamber() override {
        // Trigger an encounter (change scene to battle, much like pokemon)
    }
};
#endif // MOBCHAMBER_HPP