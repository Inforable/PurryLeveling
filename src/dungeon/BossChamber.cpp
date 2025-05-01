#include "dungeon/BossChamber.hpp"
#include <iostream>

BossChamber::BossChamber()
    : MobChamber(false, false, false, false, -1), isCleared(false) { // Initialize as a Boss chamber with no doors by default
        this->setType('B');
}

BossChamber::BossChamber(bool up, bool down, bool right, bool left, int eventID, bool isExit)
    : MobChamber(up, down, right, left, -1, eventID, isExit), isCleared(false) {
        this->setType('B');
}

BossChamber::~BossChamber() {}

void BossChamber::visitChamber() {
    if (!isVisited) setIsVisited(true);
    if (isCleared) {
        std::cout << "You have entered a cleared Boss Chamber. You may go back from here." << std::endl;
    } else {
        std::cout << "You have entered a Boss Chamber!" << std::endl;
        std::cout << "Placeholder: Triggering boss battle scene..." << std::endl;
        isCleared = true;
    }
}