#ifndef _CHAMBER_H_
#define _CHAMBER_H_
using namespace std;

class Chamber {
    private:
        char type; //S = start(default), M = mob, B = boss, C = chest, R = regen
        bool isVisited;
        bool isRevealed;
        bool up;
        bool down;
        bool right;
        bool left;

    public:
        Chamber(char type, bool up, bool down, bool right, bool left);
        virtual ~Chamber() = 0;
        char getType() const;
        bool getIsVisited();
        void setIsVisited(bool visited);

        bool getUp() const;
        bool getDown() const;
        bool getRight() const;
        bool getLeft() const;

        void setType(char type);
        void setUp(bool value);
        void setDown(bool value);
        void setRight(bool value);
        void setLeft(bool value);

        virtual void visitChamber() = 0;
};

#endif
