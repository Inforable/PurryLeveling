#ifndef _ITEM_HPP
#define _ITEM_HPP

#include <string>
#include <vector>
#include "effect/Effect.hpp"
using namespace std;

class Item
{
protected:
    std::string id;
    std::string name;
    string rarity; // E, D, C, B, A, S
    int baseValuePhysical;
    int baseValueMagical;
    int finalValuePhysical;
    int finalValueMagical;
    vector<string> effects;

public:
    // ctor
    Item(string id, string name, string rarity, int baseValuePhysical, int baseValueMagical, int finalValuePhysical, int finalValueMagical, const vector<string> &effects);

    // dtor
    virtual ~Item();

    std::string getId() const;
    std::string getName() const;
    string getRarity() const;
    int getBaseValuePhysical() const;
    int getBaseValueMagical() const;
    int getFinalValuePyhsical() const;
    int getFinalValueMagical() const;
    // std::vector<std::shared_ptr<Effect>> getEffects() const;
    vector<string> getEffects() const;
    virtual int onDamageTaken(Unit *caster, Unit *target, int damage, bool isPhysical);
    // virtual bool onEffectTaken(Unit *caster, Unit *target, std::shared_ptr<Effect> effect);
    virtual void onTurnStart(Unit *target);
    virtual void onTurnEnd(Unit *target);

    virtual string getType() const = 0;
    // virtual void applyEffect() = 0;
};

#endif