#include "effect/instant/HPStealEffect.hpp"
#include <iostream>
#include "unit/Unit.hpp"

HPStealEffect::HPStealEffect(std::string name, std::string description, float dmgMultiplier, float healMultiplier, bool isPhysical, bool isBuff) 
:
    Effect(name, description, EffectTag::HP_STEAL, isPhysical, isBuff), damageMultiplier(dmgMultiplier), healMultiplier(healMultiplier)
{
}

HPStealEffect::~HPStealEffect() {}

std::shared_ptr<Effect> HPStealEffect::clone() const {
    return std::make_shared<HPStealEffect>(*this);
}

void HPStealEffect::apply(Unit* caster, Unit* target) {
    std::cout << "DEBUG HPSteal" << std::endl;
    if (target->onEffectTaken(caster,clone())) {
        if (this->isPhysical) {
            int casterSTR = caster->getEffectiveStats().getSTR();
            int damage = target->onDamageTaken(nullptr, casterSTR*damageMultiplier, isPhysical);
            caster->onHealTaken(caster, damage*healMultiplier);
        }
        else {
            int casterINT = caster->getEffectiveStats().getINT();
            int damage = target->onDamageTaken(caster, casterINT*damageMultiplier, isPhysical);
            caster->onHealTaken(caster, damage*healMultiplier);
        }
    }
}