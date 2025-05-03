#ifndef CHAMBER_BLUEPRINT_HPP
#define CHAMBER_BLUEPRINT_HPP
//chamber fixed data for msq
struct ChamberBlueprint {
    int x,y;
    char type;
    int eID;
    int branchID;
    bool up, down, left, right;
    bool isExit = false;
};

#endif