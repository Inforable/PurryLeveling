#ifndef BOSSCHAMBER_HPP
#define BOSSCHAMBER_HPP

#include "Chamber.hpp"
#include "MobChamber.hpp"

class BossChamber : public MobChamber {
private:
    bool isCleared;
public:
    // Constructor
    BossChamber();

    BossChamber(bool up, bool down, bool right, bool left, int branchID = -1, int eventID = -1, bool isExit = false);

    // Destructor
    ~BossChamber();

    void visitChamber() override;
    
    
};

#endif