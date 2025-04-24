#include "BossChamber.hpp"
#include <iostream>

// Constructor
BossChamber::BossChamber()
    : MobChamber(false, false, false, false), isCleared(false) { // Initialize as a Boss chamber with no doors by default
}

BossChamber::BossChamber(bool up, bool down, bool right, bool left)
    : MobChamber(up, down, right, left), isCleared(false) {
        this->setType('B');
}

// Destructor
BossChamber::~BossChamber() {}

// Override visitChamber
void BossChamber::visitChamber() {
    if (isCleared) {
        std::cout << "You have entered a cleared Boss Chamber. You may go back from here." << std::endl;
    } else {
        std::cout << "You have entered a Boss Chamber!" << std::endl;
        std::cout << "Placeholder: Triggering boss battle scene..." << std::endl;
        isCleared = true;
    }
}