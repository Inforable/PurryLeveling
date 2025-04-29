// #include "dungeon/Floor.hpp"
// #include <iostream>
// using namespace std;

// int main() {
//     Floor myFloor('C');

//     cout << "Generated Chambers:" << endl;
//     myFloor.printFloor();
//     myFloor.printFloorRevealed();

//     std::cout << "\nVisiting entrance at (0, 0)..." << endl;
//     myFloor.visitChamber(0, 0);
//     myFloor.printFloorRevealed();

//     // Visit a Chamber using user input by entering directions
//     int currentX = 0, currentY = 0;

//     // Loop to visit chambers based on user input
//     std::string direction;
//     while (myFloor.getChamber(currentX, currentY)->getType() != 'B') {
//         std::cout << "\nEnter direction (up, down, left, right) or 'exit' to quit: ";
//         std::cin >> direction;

//         if (direction == "exit") {
//             break;
//         }

//         int newX = currentX, newY = currentY;

//         if (direction == "up") {
//             newY -= 1;
//         } else if (direction == "down") {
//             newY += 1;
//         } else if (direction == "left") {
//             newX -= 1;
//         } else if (direction == "right") {
//             newX += 1;
//         } else {
//             std::cout << "Invalid direction. Try again." << std::endl;
//             continue;
//         }
//         if (myFloor.hasChamber(newX, newY)) {
//             currentX = newX;
//             currentY = newY;
//             myFloor.visitChamber(currentX, currentY);
//             std::cout << "\nVisited chamber at (" << currentX << ", " << currentY << ")" << std::endl;
//             myFloor.printFloorRevealed();
//         } else {
//             std::cout << "No chamber in that direction" << std::endl;
//         }
//     }
//     cout << "Game over" << std::endl;

//     return 0;
// }
