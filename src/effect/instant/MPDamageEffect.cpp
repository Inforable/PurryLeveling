#include "effect/instant/MPDamageEffect.hpp"
#include "unit/Unit.hpp"


MPDamageEffect::MPDamageEffect(std::string name, std::string description, float damageMultiplier) 
:     Effect(name, description, EffectTag::MP_DAMAGE, false, false), damageMultiplier(damageMultiplier)
{

}
MPDamageEffect::~MPDamageEffect() 
{

}
std::shared_ptr<Effect> MPDamageEffect::clone() const 
{
    return std::make_shared<MPDamageEffect>(*this);
}
void MPDamageEffect::apply(Unit* caster, Unit* target) 
{
    if (target->onEffectTaken(caster,clone())) {
        int targetCurrentMP = target->getCurrentMana();
            if (isPhysical) {
                target->onDamageTaken(target, caster->getMaxMana()*damageMultiplier, isPhysical);
                caster->setCurrentMP(0);
            }
            else {
                target->onDamageTaken(target, caster->getMaxMana()*damageMultiplier, isPhysical);
                caster->setCurrentMP(0);
            }
    }
}