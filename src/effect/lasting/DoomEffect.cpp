#include "effect/lasting/DoomEffect.hpp"
#include "unit/Unit.hpp"
#include "effect/instant/InstantDeathEffect.hpp"

DoomEffect::DoomEffect(std::string name, std::string description, int duration, bool isImmutable)
: LastingEffect(name, description, EffectTag::DOOM, duration, true, false, isImmutable)
{

}
DoomEffect::~DoomEffect() {
}

std::shared_ptr<Effect> DoomEffect::clone() const {
    return std::make_shared<DoomEffect>(*this);
}

void DoomEffect::onTurnEnd(Unit* target) {
    decrementDuration();
    if (remainingDuration == 0) {
        InstantDeathEffect instantDeath;
        instantDeath.apply(nullptr, target);
        remove(target);
    }
}