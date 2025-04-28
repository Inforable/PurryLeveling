#include "effect/instant/InstantDeathEffect.hpp"
InstantDeathEffect::InstantDeathEffect() 
: Effect("Instant Death", "Instant Death", EffectTag::INSTANT_DEATH, false, false);
{
}
InstantDeathEffect::~InstantDeathEffect()
{
    
}
void apply(Unit* caster, Unit* target)
{
    if (target->onEffectTaken(caster, this)) {
        target->onDamageTaken(target->getEffectiveStats().getHPM())
    }

    // TODO: ni blom bener, nanti tergantung kode Unitnya
}