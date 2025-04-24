#ifndef _FLOOR_H_
#define _FLOOR_H_
#include "Chamber.hpp"
using namespace std;
#include <array>
#define MAX_MAIN_CHAMBER_COUNT 7 //E = 1, D = 2, C = 3, B = 4, A = 5, S = 6
#include <unordered_map>

class Floor {
    private:
        char rank;
        int floorNumber;
        int mainChamberCount;
        int branchCount;
        int maxBranchLength;
        int minBranchLength;
        std::unordered_map<pair<int,int>, Chamber*> chambers;
        
    public:
        /*
        Default Constructor untuk floor
        rank = 'E'
        mainChamberCount = 1
        branchCount = 0;
        maxBranchLength = 0;
        minBranchLength = 0;
        populate chamberMatrix;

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
        populate chamberMatrix;
        ____
        rank = 'D'
        mainChamberCount = 2
        branchCount = 2;
        maxBranchLength = 1;
        minBranchLength = 1;
        populate chamberMatrix;
        ____
        rank = 'C'
        mainChamberCount = 3;
        branchCount = 4;
        maxBranchLength = 2;
        minBranchLength = 1;
        ____
        rank = 'B'
        mainChamberCount = 4;
        branchCount = 5;
        maxBranchLength = 2;
        minBranchLength = 1;
        ____
        rank = 'A'
        mainChamberCount = 5;
        branchCount = 6;
        maxBranchLength = 2;
        minBranchLength = 1;
        ____
        rank = 'S'
        mainChamberCount = 6;
        branchCount = 6;
        maxBranchLength = 2;
        minBranchLength = 1;
        ____
        */
        Floor(char rank);


        /*
        Arbitrary Floor
        */
        Floor(char rank, int mainChamberCount, int branchCount, int maxBranchLength, int minBranchLength);


        // Destructor
        ~Floor();


        // Place a chamber in the dungeon floor at the specified coordinates
        void placeChamber(int x, int y, Chamber* chamber);

        // Remove a chamber from the dungeon floor at the specified coordinates
        void removeChamber(int x, int y);
        

        // Generate chamberMatrix based on the rank and other parameters
        void generateChambers(char rank, int mainChamberCount, int branchCount, int maxBranchLength, int minBranchLength);
        void placeEntrance();


        // Generate a random direction for the chamber placement
        int generateRandomDirection(int prevDir);

        // Generate 
        void generateFrom(int x, int y, int chambersLeft, int prevDir, char type);

        // Visit a specific chamber in the dungeon floor
        void visitChamber(int x, int y);

        void printFloor();

};

#endif