#include "effect/lasting/FatedEffect.hpp"
#include "unit/Unit.hpp"
#include "effect/instant/DisperseEffect.hpp"

FatedEffect::FatedEffect(std::string name, std::string description, int duration, bool isPhysical, bool isBuff, bool isImmutable, bool isBadFated) 
: LastingEffect(name, description, EffectTag::FATED, duration, isPhysical, isBuff, isImmutable), isBadFated(isBadFated)
{

}

FatedEffect::~FatedEffect() {
}

bool FatedEffect::onEffectTaken(Unit* target, Effect* effect) {
    if (effect->getEffectTag() == EffectTag::DISPERSE) {
        DisperseEffect* disperse = static_cast<DisperseEffect*>(effect);
        return !((disperse->getIsPurify() && this->isBadFated) 
                || 
                (!disperse->getIsPurify() && !this->isBadFated));
    }
}


    