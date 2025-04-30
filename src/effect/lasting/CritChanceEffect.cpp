#include "effect/lasting/CritChanceEffect.hpp"
#include "unit/character/Assassin.hpp"

CritChanceEffect::CritChanceEffect(std::string name, std::string description,
    int duration, int bonusCrit, bool isStackable)
    : LastingEffect(name, description, EffectTag::CRIT_CHANCE, duration, true, true, false),
      bonusCritPerStack(bonusCrit), isStackable(isStackable) {}

void CritChanceEffect::apply(Unit* caster, Unit* target) {
  Assassin* assassin = static_cast<Assassin*>(target);
  Assassin* assassin2 = static_cast<Assassin*>(caster);
  if (assassin == assassin2) assassin->setCritChance(assassin->getCritChance() + bonusCritPerStack * stack);
}

void CritChanceEffect::remove(Unit* target) {
  Assassin* assassin = static_cast<Assassin*>(target);
  assassin->setCritChance(assassin->getCritChance() - bonusCritPerStack * stack);
  stack = 1;
}

std::shared_ptr<Effect> CritChanceEffect::clone() const {
  return std::make_shared<CritChanceEffect>(*this);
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
