#include "effect/instant/BashEffect.hpp"
#include "unit/Unit.hpp"


BashEffect::BashEffect(std::string name, std::string description, int turnCountDamage, bool isPhysical, bool isBuff) 
:     Effect(name, description, EffectTag::BASH, isPhysical, isBuff), turnCountDamage(turnCountDamage)
{

}
BashEffect::~BashEffect() 
{

}
std::shared_ptr<Effect> BashEffect::clone() const 
{
    return std::make_shared<BashEffect>(*this);
}
void BashEffect::apply(Unit* caster, Unit* target) 
{
    if (target->onEffectTaken(caster,clone())) {
        target->setTurnCount(target->getTurnCount() - turnCountDamage);
    }
}