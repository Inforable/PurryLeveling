#ifndef MOBCHAMBER_HPP
#define MOBCHAMBER_HPP
#include <vector>
// #include "Mob.hpp"

#include "EventChamber.hpp"

class MobChamber : public EventChamber
{
protected:
    // std::vector<Mob> mobs;

public:
    bool isCleared;

    // Constructor
    MobChamber();
    MobChamber(int branchID, int eventID = -1, bool isExit = false);

    MobChamber(bool up, bool down, bool right, bool left, int branchID = -1, int eventID = -1, bool isExit = false);

    // Destructor
    ~MobChamber();

    void visitChamber();
};
#endif // MOBCHAMBER_HPP