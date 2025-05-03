#include "effect/instant/MPStealEffect.hpp"
#include "unit/Unit.hpp"


MPStealEffect::MPStealEffect(std::string name, std::string description, float multiplier, bool isMPBased) 
:     Effect(name, description, EffectTag::HP_STEAL, false, false), multiplier(multiplier), isMPBased(isMPBased)
{

}
MPStealEffect::~MPStealEffect() 
{

}
std::shared_ptr<Effect> MPStealEffect::clone() const 
{
    return std::make_shared<MPStealEffect>(*this);
}
void MPStealEffect::apply(Unit* caster, Unit* target) 
{
    if (target->onEffectTaken(caster,clone())) {
        if (this->isMPBased) {
            int targetCurrentMP = target->getCurrentMana();
            target->setCurrentMP(targetCurrentMP*(1-multiplier));
            caster->setCurrentMP(caster->getCurrentMana()+targetCurrentMP*multiplier);
        }
        else {
            if (isPhysical) {
                int casterSTR = caster->getEffectiveStats().getSTR();
                target->setCurrentMP(target->getCurrentMana() - casterSTR*multiplier);
                caster->setCurrentMP(target->getCurrentMana() + casterSTR*multiplier);
            }
            else {
                int casterINT = caster->getEffectiveStats().getINT();
                target->setCurrentMP(target->getCurrentMana() - casterINT*multiplier);
                caster->setCurrentMP(target->getCurrentMana() + casterINT*multiplier);
            }
            
        }
    }
}