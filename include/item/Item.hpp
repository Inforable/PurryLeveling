#ifndef _ITEM_HPP
#define _ITEM_HPP

#include <string>
#include <vector>
#include "effect/Effect.hpp"

class Item {
protected:
  std::string id;
  std::string name;
  std::string type; // Weapon, Armor, Potion, Pendant
  char rarity; // E, D, C, B, A, S
  int baseValue;
  std::vector<std::shared_ptr<Effect>> effects;

public:
  Item(std::string id, std::string name, std::string type, char rarity, int baseValue);
  virtual ~Item();

  std::string getId() const;
  std::string getName() const;
  std::string getType() const;
  char getRarity() const;
  int getBaseValue() const;
  std::vector<std::shared_ptr<Effect>> getEffects() const;
  virtual int onDamageTaken(Unit* caster, Unit* target, int damage, bool isPhysical);
  virtual bool onEffectTaken(Unit* caster, Unit* target, std::shared_ptr<Effect> effect);
  virtual void onTurnStart(Unit* target);
  virtual void onTurnEnd(Unit* target);

  virtual void applyEffect() = 0;
};

#endif