#pragma once

#include "LastingEffect.hpp"
#include "DisperseEffect.hpp"

/**
 * @brief Unit with this effect cannot be purified if cantPurify(), or cannot be dispersed if cantDisperse()
 */
class FatedEffect : public LastingEffect {
private:
    bool isBadFated; //true if cannot be purified, false 
public:
    FatedEffect(std::string name, std::string description, int duration, bool isPhysical = true, bool isBuff, bool isImmutable bool isBadFated);
    ~FatedEffect() override;

    void apply(Unit* caster, Unit* target) override;
    void remove(Unit* target) override;
    bool onTurnStart(Unit* target) override;
    void onTurnEnd(Unit* target) override;
    int onDamageTaken(Unit* caster, Unit* target, int damage) override;
    bool onEffectTaken(Unit* target, Effect* effect) override;
};