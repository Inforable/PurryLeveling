#ifndef CHESTCHAMBER_HPP
#define CHESTCHAMBER_HPP

#include "Chamber.hpp"

class ChestChamber : public Chamber {

private:
    bool isOpened;
public:
    ChestChamber();
    ~ChestChamber();
    void openChest();
    void visitChamber() override;
};

#endif