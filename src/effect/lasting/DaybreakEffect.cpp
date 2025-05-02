#include "effect/lasting/DaybreakEffect.hpp"
#include "effect/lasting/NightfallEffect.hpp"
#include "effect/instant/DisperseEffect.hpp"
#include "battle/BattleManager.hpp"
#include "unit/Unit.hpp"
#include <iostream>


DaybreakEffect::DaybreakEffect()
: LastingEffect("Daybreak", 
    "Unit with this effect will inflict Solar Eclipse on successful skill hit", 
    EffectTag::DAYBREAK, 1, false, true, true)
{

}
DaybreakEffect::~DaybreakEffect() {

}
std::shared_ptr<Effect> DaybreakEffect::clone() const {
    return std::make_shared<DaybreakEffect>(*this);
}
void DaybreakEffect::onSuccessfulSkillHit(Unit* caster, Unit* target) {
    SolarEclipseEffect().apply(caster, target);
}
void DaybreakEffect::onTurnEnd(Unit* host) {
    remainingDuration = 0;
    NightfallEffect().apply(host, host);
}


SolarEclipseEffect::SolarEclipseEffect() 
: LastingEffect("Solar Eclipse", 
    "Penumbra (first stack): Applies Vulnerable (10%) for 2 turns. Umbra: Upgrades to Vulnerable (60%), refreshes duration.", 
    EffectTag::SOLAR_ECLIPSE, 2, false, false, false)
{
    
}

SolarEclipseEffect::~SolarEclipseEffect() 
{
}

std::shared_ptr<Effect> SolarEclipseEffect::clone() const {
    return std::make_shared<SolarEclipseEffect>(*this);
}

int SolarEclipseEffect::onDamageTaken(Unit* caster, Unit* target, int damage, bool isPhysical) {
    target->getBattleManager()->notifyEffectActivated(target, clone());
    if (umbra) return damage*(1.8);
    return damage*(1.1);
}

bool SolarEclipseEffect::onEffectTaken(Unit* target, std::shared_ptr<Effect> effect) {
    if (effect->getEffectTag() == EffectTag::SOLAR_ECLIPSE) {
        umbra = true;
        remainingDuration = 2;
        return false;  
    }
    else if (effect->getEffectTag() == EffectTag::LUNAR_ECLIPSE) {
        DisperseEffect("Eclipse",  "Remove all negative effects on target", false, true).apply(target, target);
        return false;
    }
    return true;
}