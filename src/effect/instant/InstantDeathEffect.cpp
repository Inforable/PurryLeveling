#include "effect/instant/InstantDeathEffect.hpp"
#include "battle/BattleManager.hpp"
#include "unit/Unit.hpp"
InstantDeathEffect::InstantDeathEffect() 
: Effect("Instant Death", "Instant Death", EffectTag::INSTANT_DEATH, false, false)
{
}
InstantDeathEffect::~InstantDeathEffect()
{
    
}

std::shared_ptr<Effect> InstantDeathEffect::clone() const {
    return std::make_shared<InstantDeathEffect>(*this);
}
void InstantDeathEffect::apply(Unit* caster, Unit* target)
{
    if (target->onEffectTaken(caster, clone())) {
        target->getBattleManager()->notifyEffectApplied(target, clone());
        target->setCurrentHP(0);
    }

    // TODO: ni blom bener, nanti tergantung kode Unitnya
}