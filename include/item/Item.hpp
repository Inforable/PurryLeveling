#ifndef _ITEM_HPP
#define _ITEM_HPP

#include <string>
#include <vector>
// #include "../effect/Effect.hpp"
using namespace std;

class Item {
protected:
    string id;
    string name;
    string rarity; // E, D, C, B, A, S
    int baseValue; // Base value of the item
    vector<string> effects;
    // vector<Effect*> effects;

public:
    // ctor
    Item(string id, string name, string rarity, int baseValue, vector<string> effects);

    // dtor
    virtual ~Item();

    // Getter
    string getId() const;
    string getName() const;
    string getRarity() const;
    int getBaseValue() const;
    vector<string> getEffects() const;

    virtual string getType() const = 0; 
    // virtual void applyEffect() = 0;
};

#endif