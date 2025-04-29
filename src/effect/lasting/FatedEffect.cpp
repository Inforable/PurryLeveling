#include "effect/lasting/FatedEffect.hpp"
#include "unit/Unit.hpp"
#include "effect/instant/DisperseEffect.hpp"

FatedEffect::FatedEffect(std::string name, std::string description, int duration, bool isBuff, bool isImmutable) 
: LastingEffect(name, description, EffectTag::FATED, duration, true, isBuff, isImmutable)
{

}

FatedEffect::~FatedEffect() {
}

bool FatedEffect::onEffectTaken(Unit* target, Effect* effect) {
    if (effect->getEffectTag() == EffectTag::DISPERSE) {
        DisperseEffect* disperse = static_cast<DisperseEffect*>(effect);
        return !((disperse->getIsPurify() && this->isBuff) 
                || 
                (!disperse->getIsPurify() && !this->isBuff));
    }
}
    