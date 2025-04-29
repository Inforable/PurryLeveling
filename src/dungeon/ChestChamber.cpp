#include "dungeon/ChestChamber.hpp"
#include <iostream>

ChestChamber::ChestChamber()
    : Chamber('C', false, false, false, false, -1), isOpened(false)
{
    this->setIsRevealed(false);
}
ChestChamber::ChestChamber(int branchID)
    : Chamber('C', false, false, false, false, branchID), isOpened(false)
{
    this->setIsRevealed(false);
    // cout << "\n CHEST!!!" << endl << type << endl;
}
ChestChamber::~ChestChamber() {}

// void ChestChamber::openChest() {
//     if (!isOpened) {
//         std::cout << "You have opened the chest!" << std::endl;
//         // Placeholder: Add logic for loot or rewards here
//         isOpened = true;
//     } else {
//         std::cout << "The chest is already opened." << std::endl;
//     }
// }
// void ChestChamber::visitChamber() {
//     if (!isVisited) setIsVisited(true);
//     if (isOpened) {
//         std::cout << "You have entered a Chest Chamber, but the chest is already opened." << std::endl;
//     } else {
//         std::cout << "You have entered a Chest Chamber!" << std::endl;
//         char choice;
//         std::cout << "Do you want to open the chest? (y/n): ";
//         std::cin >> choice;
//         if (choice == 'y' || choice == 'Y') {
//             openChest();
//         } else {
//             std::cout << "You chose not to open the chest." << std::endl;
//         }
//     }
// }

void ChestChamber::openChest()
{
    if (!isOpened)
    {
        std::cout << "You have opened the chest!" << std::endl;
        // Placeholder: Add logic for loot or rewards here
        isOpened = true;
    }
    else
    {
        std::cout << "The chest is already opened." << std::endl;
    }
}

void ChestChamber::visitChamber()
{
    if (!isVisited)
        setIsVisited(true);
    if (isOpened)
    {
        std::cout << "You have entered a Chest Chamber, but the chest is already opened." << std::endl;
    }
    else
    {
        std::cout << "You have entered a Chest Chamber!" << std::endl;
    }
}

bool ChestChamber::getIsOpened() {
    return isOpened;
}
