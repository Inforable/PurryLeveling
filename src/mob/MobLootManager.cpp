#include "../../include/mob/MobLootManager.hpp"
#include "../../include/item/ItemDatabase.hpp"
#include <fstream>
#include <sstream>
#include <iostream>

void MobLootManager::loadMobLoots(const string& path) {
   ifstream file(path);
    if (!file.is_open()) {
       cerr << "[ERROR] Gagal membuka file mobloot: " << path <<endl;
        return;
    }

   string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

       stringstream ss(line);
       string mobName, itemID;
        float probability;
        ss >> mobName >> itemID >> probability;

        MobLoot loot(mobName, itemID, probability);
        mobLoots.push_back(loot);
    }

    file.close();
}

void MobLootManager::printMobLoot() const {
    std::cout << "===== List Loot per Mob =====\n";
    for (const auto& loot : mobLoots) {
        std::cout << "Mob: " << loot.getMobName() << " | "
                  << "Loot Item: " << loot.getItemId() << " | "
                  << "Probability: " << loot.getProbability() << "\n";
    }
}

std::string MobLootManager::getLootItem(const string& mobName) const {
    for (const auto& loot : mobLoots) {
        if (loot.getMobName() == mobName) {
            if (RandomUtil::takeChance(loot.getProbability() * 100.f)) return loot.getItemId();
        }
    }
    return "";
}