#include "Chamber.hpp"

Chamber::Chamber(char type, bool up, bool down, bool right, bool left)
    : type(type), isVisited(false), isRevealed(false), up(up), down(down), right(right), left(left) {}

Chamber::~Chamber() {}

char Chamber::getType() const {
    return type;
}

bool Chamber::getIsVisited() {
    return isVisited;
}

void Chamber::setIsVisited(bool visited) {
    isVisited = visited;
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