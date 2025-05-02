#include "effect/lasting/ImmunityEffect.hpp"
#include "unit/Unit.hpp"

ImmunityEffect::ImmunityEffect(std::string name, std::string description, int duration, EffectTag immuneTo)
    : LastingEffect(name, description, EffectTag::IMMUNITY, duration, false, true, true), immuneTo(immuneTo) {}

ImmunityEffect::~ImmunityEffect() {
}

void ImmunityEffect::apply(Unit* caster, Unit* target) {
}

void ImmunityEffect::remove(Unit* target) {
}

std::shared_ptr<Effect> ImmunityEffect::clone() const {
    return std::make_shared<ImmunityEffect>(*this);
}

bool ImmunityEffect::onTurnStart(Unit* target) {
    if (remainingDuration > 0) {
        remainingDuration--;
    }
    return true;
}

void ImmunityEffect::onTurnEnd(Unit* target) {
}

int ImmunityEffect::onDamageTaken(Unit* caster, Unit* target, int damage, bool isPhysical) {
    return damage;
}

bool ImmunityEffect::onEffectTaken(Unit* target, std::shared_ptr<Effect> effect) {
    if (effect->getEffectTag() == immuneTo) {
        return false;
    }
    return true;
}
