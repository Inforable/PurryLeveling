#include "dungeon/MobChamber.hpp"
#include <iostream>

// Constructor
MobChamber::MobChamber()
    : EventChamber(-1, -1) {
        this->setType('M');
}

MobChamber::MobChamber(int branchID, int eventID, bool isExit)
    : EventChamber(eventID, branchID, isExit) {
        this->setType('M');
}

MobChamber::MobChamber(bool up, bool down, bool right, bool left, int branchID, int eventID, bool isExit)
    : EventChamber(eventID, branchID, isExit) {
        this->up = up;
        this->down = down;
        this->right = right;
        this->left = left;
        type = 'M';
}
// Destructor
MobChamber::~MobChamber() {}

// Override visitChamber
void MobChamber::visitChamber() {
    if (!isVisited) setIsVisited(true);
    std::cout << "You have entered a Mob Chamber!" << std::endl;
    std::cout << "Please check << endl";
}