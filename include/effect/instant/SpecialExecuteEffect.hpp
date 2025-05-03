#ifndef _SPECIAL_EXECUTE_EFFECT_HPP_
#define _SPECIAL_EXECUTE_EFFECT_HPP_

#include "effect/Effect.hpp"

class SpecialExecuteEffect : public Effect {
private:
    int damagePercent;

public:
    SpecialExecuteEffect(std::string name, std::string description, int damagePercent);
    ~SpecialExecuteEffect();
    std::shared_ptr<Effect> clone() const override;

    void apply(Unit* caster, Unit* target) override;
};

#endif // _SPECIAL_EXECUTE_EFFECT_HPP_
