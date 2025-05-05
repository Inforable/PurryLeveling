#ifndef MOBLOOT_MANAGER_HPP
#define MOBLOOT_MANAGER_HPP

#include <vector>
#include "MobLoot.hpp"
#include "util/RandomHelper.hpp"

class MobLootManager {
private:
    vector<MobLoot> mobLoots;
public:
    void loadMobLoots(const string& path);
    void printMobLoot() const;
    std::string getLootItem(const string& mobName) const;
};

#endif