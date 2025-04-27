#include "FatedEffect.hpp"

FatedEffect::FatedEffect(std::string name, std::string description, int duration, bool isPhysical, bool isBuff, bool isImmutable, bool isBadFated) 
: LastingEffect(name, description, EffectTag::FATED, duration, isPhysical, isBuff, isImmutable), isBadFated(isBadFated);
{

}

FatedEffect::~FatedEffect() {
}

FatedEffect::apply(Unit* caster, Unit* target) {
    if (target->onEffectTaken(caster, this)) {
        target->addEffect(effect);
    }
}

bool FatedEffect::onTurnStart(Unit* target) {
    return true;
}

void FatedEffect::onTurnEnd(Unit* target) {
}

int FatedEffect::onDamageTaken(Unit* target) {
    return damage;
}

bool FatedEffect::onEffectTaken(Unit* target, Effect* effect) {
    if (effect->getEffectTag() == EffectTag::DISPERSE) {
        DisperseEffect* disperse = static_cast<DisperseEffect*>(effect);
        return !((disperse->getIsPurify() && this->isBadFated) 
                || 
                (!disperse->getIsPurify() && !this->isBadFated));
    }
}
    