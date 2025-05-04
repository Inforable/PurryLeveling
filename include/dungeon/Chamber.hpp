#ifndef _CHAMBER_H_
#define _CHAMBER_H_
using namespace std;

class Chamber {
    protected:
        char type; //S = start(default), M = mob, B = boss, C = chest, R = regen, E = event
        bool isVisited;
        bool isRevealed;
        int branchID; // ID for the branch this chamber belongs to. -1 if part of critical path
        bool up;
        bool down;
        bool right;
        bool left;
        bool isExit;

    public:
        Chamber(char type, bool up, bool down, bool right, bool left, int branchID = -1, bool isExit = false);
        virtual ~Chamber();
        char getType() const;
        
        

        bool getUp() const;
        bool getDown() const;
        bool getRight() const;
        bool getLeft() const;
        bool getIsRevealed() const;
        int getBranchID() const;
        bool getIsVisited();
        
        bool hasExit() const { return isExit; }

        void setType(char type);
        void setIsVisited(bool visited);
        void setIsRevealed(bool revealed);
        void setBranchID(int id);
        void setUp(bool value);
        void setDown(bool value);
        void setRight(bool value);
        void setLeft(bool value);
        void setExit(bool e) { isExit = e; }
        
        void reveal();
        virtual void visitChamber();
};

#endif
