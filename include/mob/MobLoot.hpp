#ifndef MOBLOOT_HPP
#define MOBLOOT_HPP

#include <string>
using namespace std;

class MobLoot {
private:
    string mobName;
    string itemId;
    float probability;

public:
    MobLoot(string mobName, string itemId, float probability);

    string getMobName() const;
    string getItemId() const;
    float getProbability() const;
};

#endif