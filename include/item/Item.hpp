#ifndef _ITEM_HPP
#define _ITEM_HPP

#include <string>
#include <vector>
using namespace std;

class Item {
protected:
    string id;
    string name;
    string rarity; // E, D, C, B, A, S
    int baseValuePhysical;
    int baseValueMagical;
    int finalValuePhysical;
    int finalValueMagical;
    vector<string> effects;

public:
    // ctor
    Item(string id, string name, string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const vector<string>& effects);

    // dtor
    virtual ~Item();

    // Getter
    string getId() const;
    string getName() const;
    string getRarity() const;
    int getBaseValuePhysical() const;
    int getBaseValueMagical() const;
    int getFinalValuePyhsical() const;
    int getFinalValueMagical() const;
    vector<string> getEffects() const;

    virtual string getType() const = 0; 
    // virtual void applyEffect() = 0;
};

#endif