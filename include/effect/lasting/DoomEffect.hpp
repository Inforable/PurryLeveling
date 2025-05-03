#pragma once 

#include "effect/LastingEffect.hpp"

/**
 * @brief Unit with this effect will get InstantDeath when this effect's duration reaches zero
 */
class DoomEffect : public LastingEffect {
public:
    DoomEffect(std::string name, std::string description, int duration, bool isImmutable);
    ~DoomEffect() override;
    std::shared_ptr<Effect> clone() const;
    void onTurnEnd(Unit* target) override;
};