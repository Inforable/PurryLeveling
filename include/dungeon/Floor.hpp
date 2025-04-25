#ifndef _FLOOR_H_
#define _FLOOR_H_
#include "Chamber.hpp"
#include "BossChamber.hpp"
#include "MobChamber.hpp"
#include "ChestChamber.hpp"
#include "RegenChamber.hpp"
using namespace std;
#include <array>
#define MAX_MAIN_CHAMBER_COUNT 7 //E = 1, D = 2, C = 3, B = 4, A = 5, S = 6
#define CHEST_SPAWN_CHANCE 10
#include <unordered_map>

class Floor {
    private:
        char rank;
        int currentX;
        int currentY;
        int floorNumber;
        int mainChamberCount;
        int branchCount;
        int maxBranchLength;
        int minBranchLength;
        int regenChamberCount;
        int chestChamberCount;
        bool isCleared;
        unordered_map<int, unordered_map<int, Chamber*>> chambers;

        
    public:
        /*
        Default Constructor untuk floor
        rank = 'E'
        mainChamberCount = 1
        branchCount = 0;
        maxBranchLength = 0;
        minBranchLength = 0;
        populate chamberMatrix;
        regen = 0;
        chest = 0;

        */
        Floor();
        
        
        /*
        Default Constructor untuk dungeon
        ____
        rank = 'E'
        mainChamberCount = 1 (langsung boss)
        branchCount = 0;
        maxBranchLength = 0;
        minBranchLength = 0;
        regen = 0;
        chest = 0;
        populate chamberMatrix;
        ____
        rank = 'D'
        mainChamberCount = 2
        branchCount = 2;
        maxBranchLength = 1;
        minBranchLength = 1;
        regen = 0;
        chest = 0;
        
        ____
        rank = 'C'
        mainChamberCount = 3;
        branchCount = 4;
        maxBranchLength = 2;
        minBranchLength = 1;
        regen = 2;
        chest = 0-1;
        ____
        rank = 'B'
        mainChamberCount = 4;
        branchCount = 5;
        maxBranchLength = 2;
        minBranchLength = 1;
        regen = 3;
        chest = 0-2;
        ____
        rank = 'A'
        mainChamberCount = 5;
        branchCount = 6;
        maxBranchLength = 2;
        minBranchLength = 1;
        regen = 3;
        chest = 0-2;
        ____
        rank = 'S'
        mainChamberCount = 6;
        branchCount = 6;
        maxBranchLength = 2;
        minBranchLength = 1;
        regen = 4;
        chest = 0-2;
        ____
        */
        Floor(char rank);
        Floor(int floorNumber, char rank);


        /*
        Arbitrary Floor
        */
        Floor(char rank, int mainChamberCount, int branchCount, int maxBranchLength, int minBranchLength);


        // Destructor
        ~Floor();
        
        // Getters
        Chamber* getChamber(int x, int y);
        // Getters for rank, floorNumber, mainChamberCount, branchCount, maxBranchLength, minBranchLength
        char getRank() const;
        int getFloorNumber() const;
        int getMainChamberCount() const;
        int getBranchCount() const;
        int getMaxBranchLength() const;
        int getMinBranchLength() const;
        bool getIsCleared() const;
        // Getters for currentX and currentY
        int getX() const;
        int getY() const;
        
        // Setters
        void setRank(char rank);
        void setFloorNumber(int floorNumber);
        void setMainChamberCount(int mainChamberCount);
        void setBranchCount(int branchCount);
        void setMaxBranchLength(int maxBranchLength);
        void setMinBranchLength(int minBranchLength);
        void setIsCleared(bool isCleared);
        // Setters for currentX and currentY
        void setPosition(int x, int y);


        // Checks if a chamber exists at the specified coordinates
        bool hasChamber(int x, int y) const;

        // Place a chamber in the dungeon floor at the specified coordinates
        void placeChamber(int x, int y, Chamber* chamber);
        // Remove a chamber from the dungeon floor at the specified coordinates
        void removeChamber(int x, int y);
        // Generate chamberMatrix based on the rank and other parameters
        void generateChambers(char rank, int mainChamberCount, int branchCount, int maxBranchLength, int minBranchLength);
        // Place the entrance chamber at the starting position (0, 0)
        void placeEntrance();

        // Generate a random direction for the chamber placement
        int generateRandomDirection(int prevDir);
        // Connect two chambers in the dungeon floor
        // dir = 0: up, 1: down, 2: right, 3: left
        void connectDoors(int x1, int y1, int x2, int y2, int dir);
        // Generate 
        bool generateCriticalPath(int x, int y, int chambersLeft, int prevDir, char type);
        bool generateBranchPath(int x, int y, int chambersLeft, int prevDir, char type, int branchID, int branchLength);

        // Visit a specific chamber in the dungeon floor
        void visitChamber(int x, int y);

        void printFloor();
        void printFloorRevealed();

};

#endif