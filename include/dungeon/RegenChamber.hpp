#ifndef REGENCHAMBER_HPP
#define REGENCHAMBER_HPP

#include "Chamber.hpp"

class RegenChamber : public Chamber {
private:
    bool isUsed;
public:
    RegenChamber();
    RegenChamber(int branchID);
    ~RegenChamber();

    void regenerate(); // Function to handle regeneration logic

    void visitChamber() override; // Override the visitChamber method from Chamber

    bool getIsUsed();
};

#endif