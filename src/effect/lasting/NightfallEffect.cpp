#include "effect/lasting/NightfallEffect.hpp"
#include "effect/lasting/DaybreakEffect.hpp"
#include "effect/instant/DisperseEffect.hpp"
#include "battle/BattleManager.hpp"
#include "unit/Unit.hpp"
#include <iostream>


NightfallEffect::NightfallEffect()
: LastingEffect("Nightfall", 
    "Unit with this effect will inflict Solar Eclipse on successful skill hit", 
    EffectTag::NIGHTFALL, 1, false, true, true)
{

}
NightfallEffect::~NightfallEffect() {

}
std::shared_ptr<Effect> NightfallEffect::clone() const {
    return std::make_shared<NightfallEffect>(*this);
}
void NightfallEffect::onSuccessfulSkillHit(Unit* caster, Unit* target) {
    LunarEclipseEffect().apply(caster, target);
}
void NightfallEffect::onTurnEnd(Unit* host) {
    remainingDuration = 0;
    DaybreakEffect().apply(host, host);
}


LunarEclipseEffect::LunarEclipseEffect() 
: LastingEffect("Lunar Eclipse", 
    "Penumbra (first stack): Applies Weaken (10%) for 2 turns. Umbra: Upgrades to Weaken (60%), refreshes duration.", 
    EffectTag::LUNAR_ECLIPSE, 2, false, false, false)
{
}

LunarEclipseEffect::~LunarEclipseEffect() 
{
}

std::shared_ptr<Effect> LunarEclipseEffect::clone() const {
    return std::make_shared<LunarEclipseEffect>(*this);
}

void LunarEclipseEffect::apply(Unit* caster, Unit* target) {
    if (target->onEffectTaken(caster, clone())) {
        target->addEffect(std::make_shared<LunarEclipseEffect>(*this));
        target->modifyUnitSTR
        (
            target->getEffectiveStats().getSTR()*(0.9)
        );
        
        target->modifyUnitINT
        (
            target->getEffectiveStats().getINT()*(0.9)
        );
        target->getBattleManager()->notifyEffectApplied(target, clone());
    }
}

void LunarEclipseEffect::remove(Unit* caster, Unit* target) {
    if (umbra) {
        target->modifyUnitSTR
        (
            target->getEffectiveStats().getSTR()/(0.2)
        );
        
        target->modifyUnitINT
        (
            target->getEffectiveStats().getINT()/(0.2)
        );
    }
    else {
        target->modifyUnitSTR
        (
            target->getEffectiveStats().getSTR()/(0.9)
        );
        
        target->modifyUnitINT
        (
            target->getEffectiveStats().getINT()/(0.9)
        );
    }
}

bool LunarEclipseEffect::onEffectTaken(Unit* target, std::shared_ptr<Effect> effect) {
    if (effect->getEffectTag() == EffectTag::LUNAR_ECLIPSE) {
        if (!umbra) 
        {
            // Reset target's stats modified by Penumbra
            target->modifyUnitSTR
            (
                target->getEffectiveStats().getSTR()/(0.9)
            );
            
            target->modifyUnitINT
            (
                target->getEffectiveStats().getINT()/(0.9)
            );

            // Modify target stats by Umbra
            target->modifyUnitSTR
            (
                target->getEffectiveStats().getSTR()*(0.2)
            );
            
            target->modifyUnitINT
            (
                target->getEffectiveStats().getINT()*(0.2)
            );
            umbra = true;
        }
        remainingDuration = 2;
        return false;
    }
    else if (effect->getEffectTag() == EffectTag::SOLAR_ECLIPSE) {
        DisperseEffect("Eclipse",  "Remove all negative effects on target", false, true).apply(target, target);
        return false;
    }
    return true;
}