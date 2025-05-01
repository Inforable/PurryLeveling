// // MagePassiveEffects.hpp
// #pragma once

// #include "effect/LastingEffect.hpp"

// class EnlightenedEffect : public LastingEffect {
// private:
//     int manaPercent;
// public:
//     EnlightenedEffect(std::string name, std::string description, int countdownTurns, int manaPercent);
//     std::shared_ptr<Effect> clone() const override;
//     void onTurnEnd(Unit* target) override;
// };

// class DaybreakEffect : public LastingEffect {
// public:
//     DaybreakEffect();
//     std::shared_ptr<Effect> clone() const override;
//     bool onTurnStart(Unit* target) override;
// };

// class NightfallEffect : public LastingEffect {
// public:
//     NightfallEffect();
//     std::shared_ptr<Effect> clone() const override;
//     bool onTurnStart(Unit* target) override;
// };