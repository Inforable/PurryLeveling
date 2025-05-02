#include "effect/instant/SpecialExecuteEffect.hpp"
#include "unit/Unit.hpp"

SpecialExecuteEffect::SpecialExecuteEffect(std::string name, std::string description, int damagePercent)
    : Effect(name, description, EffectTag::EXECUTE, false, false), damagePercent(damagePercent) {}

SpecialExecuteEffect::~SpecialExecuteEffect() {}

std::shared_ptr<Effect> SpecialExecuteEffect::clone() const {
    return std::make_shared<SpecialExecuteEffect>(*this);
}

void SpecialExecuteEffect::apply(Unit* caster, Unit* target) {
    if (!target) return;

    bool hasPoison = false;
    bool hasSleep = false;
    bool hasVulnerable = false;

    for (std::shared_ptr<Effect> eff : target->getEffects()) {
        if (eff->getEffectTag() == EffectTag::POISON) hasPoison = true;
        if (eff->getEffectTag() == EffectTag::SLEEP) hasSleep = true;
        if (eff->getEffectTag() == EffectTag::VULNERABLE) hasVulnerable = true;
    }

    if (hasPoison && hasSleep && hasVulnerable) {
        int finalDamage = target->getMaxHP() * damagePercent / 100;
        target->onDamageTaken(caster, finalDamage, isPhysical);
    }
}
