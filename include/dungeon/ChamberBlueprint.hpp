#ifndef CHAMBER_BLUEPRINT_HPP
#define CHAMBER_BLUEPRINT_HPP
//chamber fixed data for msq

class ChamberBlueprint {
private:
    int x,y;
    char type;
    int eID;
    int branchID;
    bool up, down, left, right;
    bool isExit;
public:
    ChamberBlueprint();
    //setter and getter

    void setPoint(int x, int y);
    void setType(char t);
    void setEvent(int id);
    void setBranch(int id);
    void setDir(bool up, bool down, bool left, bool right);
    void setExit(bool isExit);

    int getX() const;
    int getY() const;
    char getType() const;
    int getEvent() const;
    int getBranch() const;
    bool getUp() const;
    bool getDown() const;
    bool getLeft() const;
    bool getRight() const;
    bool getExit() const;
};
#endif