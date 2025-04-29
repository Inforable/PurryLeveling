#include "dungeon/RegenChamber.hpp"
#include <iostream>

RegenChamber::RegenChamber()
    : Chamber('R', false, false, false, false, -1), isUsed(false)
{
    this->setIsRevealed(false);
}

RegenChamber::RegenChamber(int branchID)
    : Chamber('R', false, false, false, false, branchID), isUsed(false)
{
    this->setIsRevealed(false);
    // cout << "\n REGEN!!!" << endl << type << endl;
}

RegenChamber::~RegenChamber() {}

// void RegenChamber::regenerate() {
//     if (!isUsed) {
//         std::cout << "You have used the Regen Chamber!" << std::endl;
//         // Placeholder: Add logic for regeneration here
//         isUsed = true;
//     } else {
//         std::cout << "The Regen Chamber has already been used." << std::endl;
//     }
// }
// void RegenChamber::visitChamber() {
//     if (!isVisited) setIsVisited(true);
//     if (isUsed) {
//         std::cout << "You have entered a Regen Chamber, but it has already been used." << std::endl;
//     } else {
//         std::cout << "You have entered a Regen Chamber! Do you want to use it? (y/n): ";
//         char choice;
//         std::cin >> choice;
//         if (choice == 'y' || choice == 'Y') {
//             regenerate();
//         } else {
//             std::cout << "You chose not to use the Regen Chamber." << std::endl;
//         }
//     }
// }

void RegenChamber::regenerate()
{
    if (!isUsed)
    {
        std::cout << "You have used the Regen Chamber!" << std::endl;
        // Placeholder: Add logic for regeneration here
        isUsed = true;
    }
    else
    {
        std::cout << "The Regen Chamber has already been used." << std::endl;
    }
}
void RegenChamber::visitChamber()
{
    if (!isVisited)
        setIsVisited(true);
    if (isUsed)
    {
        std::cout << "You have entered a Regen Chamber, but it has already been used." << std::endl;
    }
    else
    {
        std::cout << "You have entered a Regen Chamber!";
    }
}

bool RegenChamber::getIsUsed()
{
    return isUsed;
}
