// #include "CLIcontroller.hpp"
// void controlPlayer(Character* player, std::vector<Unit*> enemies, std::vector<Unit*> allies) {
//     // Example of how to control the player character
//     std::string command;
//     while (true) {
//         std::cout << "Enter command (attack/useSkill): ";
//         std::cin >> command;
        
//         if (command == "attack") {
//             int targetIndex;
//             std::cout << "Select target index: ";
//             std::cin >> targetIndex;
//             if (targetIndex >= 0 && targetIndex < enemies.size()) {
//                 player->attack(enemies[targetIndex]);
//             } else {
//                 std::cout << "Invalid target index." << std::endl;
//             }
//         } else if (command == "skill") {
//             int skillIndex;
//             int targetIndex;
//             std::cout << "Enter skill choice: ";
//             std::cin >> skillName;
//             std::cout << "Select target index: ";
//             std::cin >> targetIndex;
//             if (targetIndex >= 0 && targetIndex < enemies.size()) {
//                 player->skillList[skillIndex]->cast(skillName, {enemies[targetIndex]}, 0);
//             } else {
//                 std::cout << "Invalid target index." << std::endl;
//             }

//         } else {
//             std::cout << "Unknown command." << std::endl;
//         }
//     }
// }