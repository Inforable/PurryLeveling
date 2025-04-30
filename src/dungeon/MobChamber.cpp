#include "dungeon/MobChamber.hpp"
#include <iostream>

// Constructor
MobChamber::MobChamber()
    : Chamber('M', false, false, false, false, -1) {
        this->setIsRevealed(false);
}
MobChamber::MobChamber(int branchID)
    : Chamber('M', false, false, false, false, branchID) {
        this->setIsRevealed(false);
}

MobChamber::MobChamber(bool up, bool down, bool right, bool left, int branchID, bool isExit)
    : Chamber('M', up, down, right, left, branchID, isExit) {
}
// Destructor
MobChamber::~MobChamber() {}

// Override visitChamber
void MobChamber::visitChamber() {
    if (!isVisited) setIsVisited(true);
    std::cout << "You have entered a Mob Chamber!" << std::endl;
    std::cout << "Please check << endl";
}