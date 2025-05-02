#include "effect/lasting/SleepEffect.hpp"
#include "battle/BattleManager.hpp"
#include "unit/Unit.hpp"


SleepEffect::SleepEffect(std::string name, std::string description, 
    int duration, bool isBuff, bool isImmutable) : 
    LastingEffect(name, description, EffectTag::SLEEP, duration, true, isBuff, isImmutable)
{
}

SleepEffect::~SleepEffect() {
}

std::shared_ptr<Effect> SleepEffect::clone() const {
    return std::make_shared<SleepEffect>(*this);
}

bool SleepEffect::onTurnStart(Unit* target) {
    target->getBattleManager()->notifyEffectActivated(target, clone());
    return false;
}

int SleepEffect::onDamageTaken(Unit* caster, Unit* target, int damage, bool isPhysical) {
    if (caster != nullptr) {
        // remove(target);
        remainingDuration = 0;
    }
    return damage;
}
