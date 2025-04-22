#ifndef _UNIT_HPP
#define _UNIT_HPP

#include <string>
#include <vector>
#include <map>
#include <utility>
#include "skill/Skill.hpp"
#include "effect/Effect.hpp"

class Unit {
protected:
  // Nama entitas (bisa karakter atau mob)
  std::string name;

  // Level unit, memengaruhi scaling stat & damage
  // Mob juga punya level (Konvensi aja)
  int level;

  // Health Points (HP): status hidup unit
  int currentHP, maxHP;

  // Mana Points (MP): sumber daya untuk menggunakan skill
  int currentMana, maxMana;

  // Regenerasi HP dan Mana setiap turn
  int healthRegen, manaRegen;

  // Base attack damage (tanpa skill)
  int attackDamage;

  // Daftar skill yang dimiliki unit
  std::vector<Skill*> skills;

  // Daftar efek aktif (buff/debuff) pada unit
  std::vector<Effect*> activeEffects;

  std::map<std::string, int> stats;

public:
  Unit(std::string name, int level);
  virtual ~Unit();

  std::string getName() const;
  int getLevel() const;
  int getCurrentHP() const;
  int getMaxHP() const;
  int getCurrentMana() const;
  int getMaxMana() const;

  void takeDamage(int amount);
  void heal(int amount);
  void restoreMana(int amount);

  void addSkill(Skill* skill);
  void removeSkill(const std::string& skillName);
  void addEffect(Effect* effect);
  void removeEffect(const std::string& effectName);

  // Di-override Turunan 

  // Attack dasar ke target
  virtual void attack(Unit* target) = 0;

  // Gunakan skill ke target
  virtual void useSkill(Skill* skill, Unit* target) = 0;

  // Reset state unit (efek, summon, rage, dll)
  virtual void reset() = 0;
};

#endif