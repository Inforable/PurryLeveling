#include "effect/lasting/StunEffect.hpp"
#include "unit/Unit.hpp"
#include "battle/BattleManager.hpp"
#include <iostream>


StunEffect::StunEffect(std::string name, std::string description, 
    int duration, bool isImmutable) : 
    LastingEffect(name, description, EffectTag::STUN, duration, false, false, isImmutable)
{
}

std::shared_ptr<Effect> StunEffect::clone() const {
    return std::make_shared<StunEffect>(*this);
}

StunEffect::~StunEffect() {
}

bool StunEffect::onTurnStart(Unit* target) {
    target->getBattleManager()->notifyEffectActivated(target, clone());
    return false;
}
