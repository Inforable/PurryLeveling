#include "effect/lasting/FatedEffect.hpp"
#include "unit/Unit.hpp"
#include "effect/instant/DisperseEffect.hpp"

FatedEffect::FatedEffect(std::string name, std::string description, int duration, bool isBuff, bool isImmutable) 
: LastingEffect(name, description, EffectTag::FATED, duration, true, isBuff, isImmutable)
{

}

FatedEffect::~FatedEffect() {
}

std::shared_ptr<Effect> FatedEffect::clone() const {
    return std::make_shared<FatedEffect>(*this);
}

bool FatedEffect::onEffectTaken(Unit* target, std::shared_ptr<Effect> effect) {
    if (effect->getEffectTag() == EffectTag::DISPERSE) {
        std::shared_ptr<DisperseEffect> disperse = std::dynamic_pointer_cast<DisperseEffect>(effect);
        return !((disperse->getIsBuff() && this->isBuff) 
                || 
                (!disperse->getIsBuff() && !this->isBuff));
    }
}
    