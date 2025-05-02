#pragma once

#include "effect/Effect.hpp"


class MPDamageEffect : public Effect {
    private:
        float damageMultiplier; 
    public:
        
        MPDamageEffect(std::string name, std::string description, float damageMultiplier = 1);
        ~MPDamageEffect() override;
        std::shared_ptr<Effect> clone() const override;
        void apply(Unit* caster, Unit* target) override;
};