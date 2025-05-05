#include "dungeon/Floor.hpp"
#include <iostream>
#include <random>
#include <ctime>

Floor::Floor()
    : rank('E'), floorNumber(1), mainChamberCount(1), branchCount(0),
      maxBranchLength(0), minBranchLength(0), isCleared(false)
{
    generateChambers(rank, mainChamberCount, branchCount, maxBranchLength, minBranchLength);
}

Floor::Floor(char rank)
    : rank(rank), floorNumber(1), isCleared(false)
{
    switch (rank)
    {
    case 'E':
        mainChamberCount = 1;
        branchCount = 0;
        maxBranchLength = 0;
        minBranchLength = 0;
        regenChamberCount = 0;
        chestChamberCount = 0;
        break;
    case 'D':
        mainChamberCount = 2;
        branchCount = 2;
        maxBranchLength = 1;
        minBranchLength = 1;
        regenChamberCount = 0;
        chestChamberCount = 0;
        break;
    case 'C':
        mainChamberCount = 3;
        branchCount = 4;
        maxBranchLength = 2;
        minBranchLength = 1;
        regenChamberCount = 2;
        chestChamberCount = 0;
        if (RandomUtil::takeChance(CHEST_SPAWN_CHANCE))
        {
            chestChamberCount++;
        }
        break;
    case 'B':
        mainChamberCount = 4;
        branchCount = 5;
        maxBranchLength = 2;
        minBranchLength = 1;
        regenChamberCount = 3;
        chestChamberCount = 0;
        if (RandomUtil::takeChance(CHEST_SPAWN_CHANCE))
        {
            chestChamberCount++;
        }
        if (RandomUtil::takeChance(CHEST_SPAWN_CHANCE))
        {
            chestChamberCount++;
        }
        break;
    case 'A':
        mainChamberCount = 5;
        branchCount = 6;
        maxBranchLength = 2;
        minBranchLength = 1;
        regenChamberCount = 3;
        chestChamberCount = 0;
        if (RandomUtil::takeChance(CHEST_SPAWN_CHANCE))
        {
            chestChamberCount++;
        }
        if (RandomUtil::takeChance(CHEST_SPAWN_CHANCE))
        {
            chestChamberCount++;
        }
        break;
    case 'S':
        mainChamberCount = 6;
        branchCount = 6;
        maxBranchLength = 2;
        minBranchLength = 1;
        regenChamberCount = 4;
        chestChamberCount = 0;
        if (RandomUtil::takeChance(CHEST_SPAWN_CHANCE))
        {
            chestChamberCount++;
        }
        if (RandomUtil::takeChance(CHEST_SPAWN_CHANCE))
        {
            chestChamberCount++;
        }
        break;
    case 'X':
        mainChamberCount = 99;
        branchCount = 6;
        maxBranchLength = 2;
        minBranchLength = 1;
        regenChamberCount = 8;
        chestChamberCount = 3;
        if (RandomUtil::takeChance(CHEST_SPAWN_CHANCE)) chestChamberCount++;
        if (RandomUtil::takeChance(CHEST_SPAWN_CHANCE)) chestChamberCount++;
        if (RandomUtil::takeChance(CHEST_SPAWN_CHANCE)) chestChamberCount++;
        break;
    default:
        mainChamberCount = 1;
        branchCount = 0;
        maxBranchLength = 0;
        minBranchLength = 0;
        break;
    }
    generateChambers(rank, mainChamberCount, branchCount, maxBranchLength, minBranchLength);
}

Floor::Floor(int floorNumber, char rank) : Floor(rank)
{
    this->floorNumber = floorNumber;
}

Floor::Floor(char rank, int mainChamberCount, int branchCount, int maxBranchLength, int minBranchLength)
    : rank(rank), floorNumber(1), mainChamberCount(mainChamberCount), branchCount(branchCount),
      maxBranchLength(maxBranchLength), minBranchLength(minBranchLength), isCleared(false)
{
    generateChambers(rank, mainChamberCount, branchCount, maxBranchLength, minBranchLength);
}

Floor::Floor(int floorNumber, char rank, std::vector<ChamberBlueprint> const& bp) 
    : rank(rank), floorNumber(floorNumber), isCleared(false)
{
    for (auto const& b : bp) {
        Chamber* c = nullptr;
        switch (b.getType()) {
            case 'S': c = new Chamber('S', b.getUp(), b.getDown(), b.getLeft(), b.getRight(), b.getBranch()); break;
            case 'M': c = new MobChamber(b.getBranch(), b.getEvent());   break;
            case 'C': c = new ChestChamber(b.getBranch()); break;
            case 'R': c = new RegenChamber(b.getBranch()); break;
            case 'B': c = new BossChamber(b.getUp(), b.getDown(), b.getLeft(), b.getRight(), b.getBranch(), b.getEvent());       break;
            case 'E': c = new EventChamber(b.getEvent(), b.getBranch()); break;
            default:  c = new MobChamber(b.getBranch());   break;
        }
        placeChamber(b.getX(), b.getY(), c);

        if (b.getUp())    c->setUp(true);
        if (b.getDown())  c->setDown(true);
        if (b.getLeft())  c->setLeft(true);
        if (b.getRight()) c->setRight(true);
        if (b.getExit()) c->setExit(true);
        else c->setExit(false);
    }
}

Floor::~Floor()
{
    for (auto &x_entry : chambers)
    {
        for (auto &y_entry : x_entry.second)
        {
            delete y_entry.second;
        }
    }
}

Chamber *Floor::getChamber(int x, int y)
{
    if (hasChamber(x, y))
        return chambers[x][y];
    return nullptr;
}

// getters for rank, floorNumber, mainChamberCount, branchCount, maxBranchLength, minBranchLength
char Floor::getRank() const
{
    return rank;
}
int Floor::getFloorNumber() const
{
    return floorNumber;
}
int Floor::getMainChamberCount() const
{
    return mainChamberCount;
}
int Floor::getBranchCount() const
{
    return branchCount;
}
int Floor::getMaxBranchLength() const
{
    return maxBranchLength;
}
int Floor::getMinBranchLength() const
{
    return minBranchLength;
}
bool Floor::getIsCleared() const
{
    return isCleared;
}

// Get position
int Floor::getX() const
{
    return currentX;
}
int Floor::getY() const
{
    return currentY;
}

// Setters
void Floor::setPosition(int x, int y)
{
    currentX = x;
    currentY = y;
}
void Floor::setRank(char rank)
{
    this->rank = rank;
}
void Floor::setFloorNumber(int floorNumber)
{
    this->floorNumber = floorNumber;
}
void Floor::setMainChamberCount(int mainChamberCount)
{
    this->mainChamberCount = mainChamberCount;
}
void Floor::setBranchCount(int branchCount)
{
    this->branchCount = branchCount;
}
void Floor::setMaxBranchLength(int maxBranchLength)
{
    this->maxBranchLength = maxBranchLength;
}
void Floor::setMinBranchLength(int minBranchLength)
{
    this->minBranchLength = minBranchLength;
}
void Floor::setIsCleared(bool isCleared)
{
    this->isCleared = isCleared;
}

bool Floor::hasChamber(int x, int y) const
{
    auto it = chambers.find(x);
    if (it == chambers.end())
        return false;

    const auto &innerMap = it->second;
    return innerMap.find(y) != innerMap.end();
}

void Floor::placeChamber(int x, int y, Chamber *chamber)
{
    if (chamber->getType() == 'B') {
        chamber->setExit(true);
    }
    if (x != 0 && y != 0) chamber->setIsRevealed(false);
    chambers[x][y] = chamber;
}

void Floor::removeChamber(int x, int y)
{
    if (!hasChamber(x, y))
        return;

    Chamber *chamber = chambers[x][y];

    if (chamber->getUp())
    {
        int nx = x, ny = y - 1;
        if (hasChamber(nx, ny))
            chambers[nx][ny]->setDown(false);
    }
    if (chamber->getDown())
    {
        int nx = x, ny = y + 1;
        if (hasChamber(nx, ny))
            chambers[nx][ny]->setUp(false);
    }
    if (chamber->getRight())
    {
        int nx = x + 1, ny = y;
        if (hasChamber(nx, ny))
            chambers[nx][ny]->setLeft(false);
    }
    if (chamber->getLeft())
    {
        int nx = x - 1, ny = y;
        if (hasChamber(nx, ny))
            chambers[nx][ny]->setRight(false);
    }

    delete chamber;
    chambers[x].erase(y);
}

void Floor::generateChambers(char rank, int mainChamberCount, int branchCount, int maxBranchLength, int minBranchLength)
{
    int startX = 0;
    int startY = 0;
    placeEntrance();

    generateCriticalPath(startX, startY, mainChamberCount, -1, 'M');

    vector<pair<int, int>> mainPathChambers;
    for (const auto &x_row : chambers)
    {
        for (const auto &y_cell : x_row.second)
        {
            Chamber *chamber = y_cell.second;
            if (chamber->getBranchID() == 0)
            {
                mainPathChambers.emplace_back(x_row.first, y_cell.first);
            }
        }
    }
    for (int i = 0; i < branchCount; ++i)
    {
        int branchLength = minBranchLength + (rand() % (maxBranchLength - minBranchLength + 1));

        if (!mainPathChambers.empty())
        {
            int index = rand() % mainPathChambers.size();
            int branchX = mainPathChambers[index].first;
            int branchY = mainPathChambers[index].second;
            if (i < regenChamberCount)
            {
                generateBranchPath(branchX, branchY, branchLength, -1, 'R', i + 1, branchLength); // bikin regen chamber
            }
            else if (i < regenChamberCount + chestChamberCount)
            {
                generateBranchPath(branchX, branchY, branchLength, -1, 'C', i + 1, branchLength);
            }
            else
            {
                generateBranchPath(branchX, branchY, branchLength, -1, 'M', i + 1, branchLength);
            }
        }
    }
}

void Floor::placeEntrance()
{
    placeChamber(0, 0, new Chamber('S', false, false, false, false, -1, true));
}

int Floor::generateRandomDirection(int prevDir)
{
    static std::mt19937 rng(static_cast<unsigned int>(time(nullptr)));
    std::uniform_int_distribution<int> dist(0, 3);

    int dir;
    do
    {
        dir = dist(rng);
    } while (dir == (prevDir ^ 1));
    return dir;
}

void Floor::connectDoors(int x1, int y1, int x2, int y2, int dir)
{
    if (dir == 0)
    {
        // Connect 'up'
        chambers[x1][y1]->setUp(true);
        chambers[x2][y2]->setDown(true);
    }
    else if (dir == 1)
    {
        // Connect 'down'
        chambers[x1][y1]->setDown(true);
        chambers[x2][y2]->setUp(true);
    }
    else if (dir == 2)
    {
        // Connect 'right'
        chambers[x1][y1]->setRight(true);
        chambers[x2][y2]->setLeft(true);
    }
    else if (dir == 3)
    {
        // Connect 'left'
        chambers[x1][y1]->setLeft(true);
        chambers[x2][y2]->setRight(true);
    }
    else
    {
        return;
    }
}

bool Floor::generateCriticalPath(int x, int y, int chambersLeft, int prevDir, char type)
{
    if (chambersLeft <= 0)
        return true;

    int dir = generateRandomDirection(prevDir);
    int newX = x, newY = y;
    int i;
    for (i = 0; i < 4; i++)
    {
        dir = (dir + i) % 4; // Rotate
        switch (dir)
        {
        case 0:
            newY -= 1;
            break; // Up
        case 1:
            newY += 1;
            break; // Down
        case 2:
            newX += 1;
            break; // Right
        case 3:
            newX -= 1;
            break; // Left
        }
        if (!hasChamber(newX, newY))
        {
            if (chambersLeft == 1)
            {
                placeChamber(newX, newY, new BossChamber());
            }
            else
            {
                placeChamber(newX, newY, new MobChamber(0));
            }
            connectDoors(x, y, newX, newY, dir);
            if (generateCriticalPath(newX, newY, chambersLeft - 1, dir, type))
            {
                return true;
            }
            else
            {
                removeChamber(newX, newY);
                return generateCriticalPath(x, y, chambersLeft, prevDir, type);
            }
        } 
        else {
            newX = x; newY = y;
        }
    }
    return false;
}

bool Floor::generateBranchPath(int x, int y, int chambersLeft, int prevDir, char type, int branchID, int branchLength)
{
    if (chambersLeft <= 0)
        return true;

    int dir = generateRandomDirection(prevDir);
    int newX = x, newY = y;
    for (int i = 0; i < 4; i++)
    {
        dir = (dir + i) % 4; // Rotate
        switch (dir)
        {
        case 0:
            newY -= 1;
            break; // Up
        case 1:
            newY += 1;
            break; // Down
        case 2:
            newX += 1;
            break; // Right
        case 3:
            newX -= 1;
            break; // Left
        }
        if (!hasChamber(newX, newY))
        {
            if (chambersLeft == 1)
            {
                switch (type)
                {
                case 'C':
                    placeChamber(newX, newY, new ChestChamber(branchID));
                    break;
                case 'R':
                    placeChamber(newX, newY, new RegenChamber(branchID));
                    break;
                default:
                    placeChamber(newX, newY, new MobChamber(branchID));
                    break;
                }
            }
            else
            {
                placeChamber(newX, newY, new MobChamber(branchID));
            }
            connectDoors(x, y, newX, newY, dir);
            if (generateBranchPath(newX, newY, chambersLeft - 1, dir, type, branchID, branchLength))
            {
                return true;
            }
            else
            {
                removeChamber(newX, newY);
                return generateBranchPath(x, y, chambersLeft, prevDir, type, branchID, branchLength);
            }
        } else {
            newX = x, newY = y;
        }
    }
    return false;
}

void Floor::visitChamber(int x, int y)
{
    if (hasChamber(x, y))
    {
        chambers[x][y]->visitChamber();
        setPosition(x, y);
        if (chambers[x][y]->getUp())
        {
            chambers[x][y - 1]->reveal();
        }
        if (chambers[x][y]->getDown())
        {
            chambers[x][y + 1]->reveal();
        }
        if (chambers[x][y]->getRight())
        {
            chambers[x + 1][y]->reveal();
        }
        if (chambers[x][y]->getLeft())
        {
            chambers[x - 1][y]->reveal();
        }
    }
}
void Floor::printFloor()
{
    if (chambers.empty())
        return;

    int minX = std::numeric_limits<int>::max();
    int minY = std::numeric_limits<int>::max();
    int maxX = std::numeric_limits<int>::min();
    int maxY = std::numeric_limits<int>::min();

    for (auto const &x_row : chambers)
    {
        int x = x_row.first;
        minX = std::min(minX, x);
        maxX = std::max(maxX, x);
        for (auto const &y_entry : x_row.second)
        {
            int y = y_entry.first;
            minY = std::min(minY, y);
            maxY = std::max(maxY, y);
        }
    }

    for (int y = minY; y <= maxY; ++y)
    {
        // Top doors
        for (int x = minX; x <= maxX; ++x)
        {
            if (hasChamber(x, y) && chambers[x][y]->getUp())
                std::cout << "  |  ";
            else
                std::cout << "     ";
        }
        std::cout << "\n";

        // Chambers and side doors
        for (int x = minX; x <= maxX; ++x)
        {
            if (hasChamber(x, y))
            {
                Chamber *c = chambers[x][y];
                bool left = c->getLeft();
                bool right = c->getRight();
                std::cout << (left ? "-" : " ")
                          << "[" << c->getType() << "]"
                          << (right ? "-" : " ");
            }
            else
            {
                std::cout << "     ";
            }
        }
        std::cout << "\n";

        // Bottom doors
        for (int x = minX; x <= maxX; ++x)
        {
            if (hasChamber(x, y) && chambers[x][y]->getDown())
                std::cout << "  |  ";
            else
                std::cout << "     ";
        }
        std::cout << "\n";
    }
}

void Floor::printFloorRevealed()
{
    if (chambers.empty())
        return;

    int minX = std::numeric_limits<int>::max();
    int minY = std::numeric_limits<int>::max();
    int maxX = std::numeric_limits<int>::min();
    int maxY = std::numeric_limits<int>::min();

    for (auto const &x_row : chambers)
    {
        int x = x_row.first;
        minX = std::min(minX, x);
        maxX = std::max(maxX, x);
        for (auto const &y_entry : x_row.second)
        {
            int y = y_entry.first;
            minY = std::min(minY, y);
            maxY = std::max(maxY, y);
        }
    }

    for (int y = minY; y <= maxY; ++y)
    {
        // Top doors
        for (int x = minX; x <= maxX; ++x)
        {
            Chamber *c = nullptr;
            if (hasChamber(x, y))
                c = chambers[x][y];
            bool visible = c && c->getIsRevealed();
            bool top = visible && c->getUp() && hasChamber(x, y - 1) && chambers[x][y - 1]->getIsRevealed();
            std::cout << (top ? "  |  " : "     ");
        }
        std::cout << "\n";

        // Chambers and side doors
        for (int x = minX; x <= maxX; ++x)
        {
            Chamber *c = nullptr;
            if (hasChamber(x, y))
                c = chambers[x][y];
            if (c && c->getIsRevealed())
            {
                bool left = c->getLeft() && hasChamber(x - 1, y) && chambers[x - 1][y]->getIsRevealed();
                bool right = c->getRight() && hasChamber(x + 1, y) && chambers[x + 1][y]->getIsRevealed();
                std::cout << (left ? "-" : " ")
                          << "[" << c->getType() << "]"
                          << (right ? "-" : " ");
            }
            else
            {
                std::cout << "     ";
            }
        }
        std::cout << "\n";

        // Bottom doors
        for (int x = minX; x <= maxX; ++x)
        {
            Chamber *c = nullptr;
            if (hasChamber(x, y))
                c = chambers[x][y];
            bool visible = c && c->getIsRevealed();
            bool bottom = visible && c->getDown() && hasChamber(x, y + 1) && chambers[x][y + 1]->getIsRevealed();
            std::cout << (bottom ? "  |  " : "     ");
        }
        std::cout << "\n";
    }
}

int Floor::getWidth() const
{
    if (chambers.empty())
        return 0;
    int minX = std::numeric_limits<int>::max();
    int maxX = std::numeric_limits<int>::min();
    for (auto const &x_row : chambers)
    {
        minX = std::min(minX, x_row.first);
        maxX = std::max(maxX, x_row.first);
    }
    return maxX - minX + 1;
}

// height = maxY - minY + 1
int Floor::getHeight() const
{
    if (chambers.empty())
        return 0;
    int minY = std::numeric_limits<int>::max();
    int maxY = std::numeric_limits<int>::min();
    for (auto const &x_row : chambers)
    {
        for (auto const &y_entry : x_row.second)
        {
            minY = std::min(minY, y_entry.first);
            maxY = std::max(maxY, y_entry.first);
        }
    }
    return maxY - minY + 1;
}

int Floor::getMobChamberCount() const
{
    int count = 0;
    for (auto const &row : chambers)
    {
        for (auto const &cell : row.second)
        {
            Chamber *c = cell.second;
            if (c && c->getType() == 'M')
                ++count;
        }
    }
    return count;
}