#include "effect/lasting/CritChanceEffect.hpp"
#include "unit/character/Assassin.hpp"

CritChanceEffect::CritChanceEffect(std::string name, std::string description,
    int duration, bool isPhysical, bool isBuff, int bonusCrit, bool isImmutable, bool isStackable)
    : LastingEffect(name, description, EffectTag::CRIT_CHANCE, duration, isPhysical, isBuff, isImmutable),
      bonusCritPerStack(bonusCrit), isStackable(isStackable) {}

void CritChanceEffect::apply(Unit* caster, Unit* target) {
  Assassin* assassin = static_cast<Assassin*>(target);
  assassin->setCritChance(assassin->getCritChance() + bonusCritPerStack * stack);
}

void CritChanceEffect::remove(Unit* target) {
  Assassin* assassin = static_cast<Assassin*>(target);
  assassin->setCritChance(assassin->getCritChance() - bonusCritPerStack * stack);
  stack = 1;
}

bool CritChanceEffect::onTurnStart(Unit* target) {
  if (remainingDuration > 0) {
    remainingDuration--;
  }

  if (isStackable) {
    stack++;
    Assassin* assassin = static_cast<Assassin*>(target);
    assassin->setCritChance(assassin->getCritChance() + bonusCritPerStack); // Tambah 1x per turn
  }

  return true;
}

void CritChanceEffect::onTurnEnd(Unit* target) {
  // No action needed'
  return;
}

int CritChanceEffect::onDamageTaken(Unit* caster, Unit* target, int damage) {
  // No action needed
  return damage;
}

bool CritChanceEffect::onEffectTaken(Unit* target, Effect* effect) {
  // No action needed
  return true;
}
