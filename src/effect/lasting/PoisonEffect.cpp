#include "PoisonEffect.hpp"


PoisonEffect::PoisonEffect(std::string name, std::string description, 
    int duration, float percentage, int damage, bool isPhysical, bool isBuff, bool isImmutable) : 
    LastingEffect(name, description, EffectTag::POISON, duration, isPhysical, isBuff, isImmutable), 
    percentage(percentage), damage(damage) {
}

PoisonEffect::~PoisonEffect() {
}

void PoisonEffect::apply(Unit* caster, Unit* target) {
    if (onEffectTaken(target, this)) {
        if (isPhysical) {
            damage = caster->getEffectiveStats().getSTR();
        } else {
            damage = caster->getEffectiveStats().getINT();
        }
        target->addEffect(this);
    }
}

bool PoisonEffect::onTurnStart(Unit* target) {
    int dot = damage*percentage;
    target->onDamageTaken(nullptr, dot);
    return true;
}

bool PoisonEffect::onEffectTaken(Unit* target, Effect* effect) {
    if (effect->getEffectTag() == EffectTag::DISPERSE) {
        DisperseEffect* disperse = static_cast<DisperseEffect*>(effect);
        return !((disperse->getIsPurify() && this->isBadFated) 
                || 
                (!disperse->getIsPurify() && !this->isBadFated));
    }
}