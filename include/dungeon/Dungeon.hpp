#ifndef DUNGEON_HPP
#define DUNGEON_HPP
#include "Chamber.hpp"
#include "MobChamber.hpp"
#include "BossChamber.hpp"
#include "ChestChamber.hpp"
#include "RegenChamber.hpp"
#include "Floor.hpp"
#include "util/RandomHelper.hpp"
#include <unordered_map>
using namespace std;
#include <array>
#define MAX_MAIN_CHAMBER_COUNT 7 //E = 1, D = 2, C = 3, B = 4, A = 5, S = 6
#define DOUBLE_DUNGEON_CHANCE 10
#include <utility> // For std::pair
class Dungeon {
    private:
        // Character* playerState1;
        // Character* playerState2;
        char rank;
        int floorNumber;
        int floorCount;
        int maxFloorCount;
        bool isDoubleDungeon;
        bool isDungeonCleared;
        unordered_map<int, Floor*> floors;
        
    public:
        /*
        Default Constructor untuk dungeon
        rank = 'E'
        mainChamberCount = 1
        branchCount = 0;
        maxBranchLength = 0;
        minBranchLength = 0;
        populate chamberMatrix;

        */
        Dungeon();
        
        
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
        Dungeon(char rank);
        Dungeon(const Dungeon& other); // Copy constructor
        Dungeon& operator=(const Dungeon& other); // Copy assignment operator
        ~Dungeon(); // Destructor
        void setRank(char rank);
        char getRank() const;
        
        void setFloorNumber(int floorNumber);
        int getFloorNumber() const;

        bool getIsDungeonCleared() const;

        Floor* getFloor(int number) const;
        void addFloor(int number);
        bool goToNextFloor();
        bool goToPreviousFloor();
        bool hasDoubleDungeon() const;
        const unordered_map<int, Floor*>& getAllFloors() const;

};

#endif