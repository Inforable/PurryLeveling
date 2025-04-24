#include "MobChamber.hpp"
#include <iostream>

// Constructor
MobChamber::MobChamber()
    : Chamber('M', false, false, false, false) {
}

MobChamber::MobChamber(bool up, bool down, bool right, bool left)
    : Chamber('M', up, down, right, left) {
}
// Destructor
MobChamber::~MobChamber() {}

// Override visitChamber
void MobChamber::visitChamber() {
    std::cout << "You have entered a Mob Chamber!" << std::endl;
    std::cout << "Placeholder: Triggering battle scene..." << std::endl;
}