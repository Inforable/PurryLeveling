#include "dungeon/ChamberBlueprint.hpp"

ChamberBlueprint::ChamberBlueprint()
    : x(0), y(0), type('S'), eID(-1),
      branchID(0), up(false), down(false),
      left(false), right(false), isExit(false) {}

void ChamberBlueprint::setPoint(int x, int y) { this->x = x; this->y = y; }

void ChamberBlueprint::setType(char t) { this->type = t; }

void ChamberBlueprint::setEvent(int id) { this->eID = id; }

void ChamberBlueprint::setBranch(int id) { this->branchID = id; }

void ChamberBlueprint::setDir(bool up, bool down, bool left, bool right) {
    this->up = up;
    this->down = down;
    this->left = left;
    this->right = right;
}

void ChamberBlueprint::setExit(bool isExit) { this->isExit = isExit; }

int ChamberBlueprint::getX() const { return x; }

int ChamberBlueprint::getY() const { return y; }

char ChamberBlueprint::getType() const { return type; }

int ChamberBlueprint::getEvent() const { return eID; }

int ChamberBlueprint::getBranch() const { return branchID; }

bool ChamberBlueprint::getUp() const { return up; }

bool ChamberBlueprint::getDown() const { return down; }

bool ChamberBlueprint::getLeft() const { return left; }

bool ChamberBlueprint::getRight() const { return right; }

bool ChamberBlueprint::getExit() const { return isExit; }