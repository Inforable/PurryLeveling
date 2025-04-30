#include "dungeon/Chamber.hpp"
#include <iostream>
using namespace std;

Chamber::Chamber(char type, bool up, bool down, bool right, bool left, int branchID, bool isExit)
    : type(type), isVisited(false), isRevealed(true), branchID(branchID), up(up), down(down), right(right), left(left), isExit(isExit) {}

Chamber::~Chamber() {}

char Chamber::getType() const {
    return type;
}

bool Chamber::getIsVisited() {
    return isVisited;
}
bool Chamber::getIsRevealed() const {
    return isRevealed;
}
int Chamber::getBranchID() const {
    return branchID;
}

bool Chamber::getUp() const {
    return up;
}

bool Chamber::getDown() const {
    return down;
}

bool Chamber::getRight() const {
    return right;
}

bool Chamber::getLeft() const {
    return left;
}

void Chamber::setType(char type) {
    this->type = type;
}

void Chamber::setIsVisited(bool visited) {
    isVisited = visited;
}
void Chamber::setIsRevealed(bool revealed) {
    isRevealed = revealed;
}
void Chamber::setBranchID(int id) {
    branchID = id;
}

void Chamber::setUp(bool value) {
    up = value;
}

void Chamber::setDown(bool value) {
    down = value;
}

void Chamber::setRight(bool value) {
    right = value;
}

void Chamber::setLeft(bool value) {
    left = value;
}

void Chamber::visitChamber() {
    if (!isVisited) {
        cout << "You have entered a chamber!" << endl;
        isVisited = true;
    } else {
        cout << "You have already visited this chamber." << endl;
    }
}

void Chamber::reveal() {
    if (!isRevealed) {
        isRevealed = true;
    }
}