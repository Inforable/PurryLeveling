#include "dungeon/Dungeon.hpp"

Dungeon::Dungeon() {
    this->rank = 'E';
    this->floorNumber = 1;
    this->isDoubleDungeon = false;
    Floor* floor = new Floor(1, 'E');
    floors[1] = floor;
}

Dungeon::Dungeon(char rank) {
    this->rank = rank;
    this->floorNumber = 1;
    if (RandomUtil::takeChance(DOUBLE_DUNGEON_CHANCE)) {
        this->isDoubleDungeon = true;
    }
    else {
        this->isDoubleDungeon = false;
    }

    Floor* floor = new Floor(1, rank);
    floors[1] = floor;
}

Dungeon::Dungeon(const Dungeon& other) {
    this->rank = other.rank;
    this->floorNumber = other.floorNumber;
    this->isDoubleDungeon = other.isDoubleDungeon;

    for (const auto& [num, floorPtr] : other.floors) {
        if (floorPtr) {
            floors[num] = new Floor(*floorPtr);
        }
    }
}

Dungeon& Dungeon::operator=(const Dungeon& other) {
    if (this == &other) return *this;
    for (auto& [_, floorPtr] : floors) {
        delete floorPtr;
    }
    floors.clear();

    this->rank = other.rank;
    this->floorNumber = other.floorNumber;
    this->isDoubleDungeon = other.isDoubleDungeon;

    for (const auto& [num, floorPtr] : other.floors) {
        if (floorPtr) {
            floors[num] = new Floor(*floorPtr);
        }
    }

    return *this;
}

Dungeon::~Dungeon() {
    for (auto& [_, floorPtr] : floors) {
        delete floorPtr;
    }
    floors.clear();
}

void Dungeon::setRank(char rank) {
    this->rank = rank;
}

char Dungeon::getRank() const {
    return rank;
}

void Dungeon::setFloorNumber(int floorNumber) {
    this->floorNumber = floorNumber;
}

int Dungeon::getFloorNumber() const {
    return floorNumber;
}

Floor* Dungeon::getFloor(int number) const {
    auto it = floors.find(number);
    if (it != floors.end()) {
        return it->second;
    }
    return nullptr;
}

void Dungeon::addFloor(int number) {
    if (floors.find(number) == floors.end()) {
        floors[number] = new Floor(rank);
        ++floorCount;
    }
}

bool Dungeon::goToNextFloor() {
    if (floorNumber + 1 < floorCount) {
        ++floorNumber;
        return true;
    }
    return false;
}

bool Dungeon::goToPreviousFloor() {
    if (floorNumber > 0) {
        --floorNumber;
        return true;
    }
    return false;
}

bool Dungeon::hasDoubleDungeon() const {
    return isDoubleDungeon;
}

bool Dungeon::getIsDungeonCleared() const {
    if (floorCount == maxFloorCount) {
        return floors.at(floorCount)->getIsCleared();
    }
    return false;
}

const unordered_map<int, Floor*>& Dungeon::getAllFloors() const {
    return floors;
}



