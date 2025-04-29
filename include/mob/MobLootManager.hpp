#ifndef MOBLOOT_MANAGER_HPP
#define MOBLOOT_MANAGER_HPP

#include <vector>
#include "MobLoot.hpp"

class MobLootManager {
private:
    vector<MobLoot> mobLoots;
public:
    void loadMobLoots(const string& path);
    void printMobLoot() const;
};

#endif