// // MagePassiveEffects.cpp
// #include "effect/lasting/EnlightenedEffect.hpp"
// #include "effect/instant/MPGainEffect.hpp"
// #include "effect/instant/HPGainEffect.hpp"
// #include "effect/lasting/StrengthenEffect.hpp"
// #include "unit/Unit.hpp"

// EnlightenedEffect::EnlightenedEffect(std::string name, std::string description, int countdownTurns, int manaPercent)
//     : LastingEffect(name, description, EffectTag::MP_GAIN, countdownTurns, true, true, true), manaPercent(manaPercent) {}

// std::shared_ptr<Effect> EnlightenedEffect::clone() const {
//     return std::make_shared<EnlightenedEffect>(*this);
// }

// void EnlightenedEffect::onTurnEnd(Unit* target) {
//     decrementDuration();
//     if (remainingDuration == 0) {
//         auto mpGain = std::make_shared<MPGainEffect>(name + " Regen", description, manaPercent);
//         mpGain->apply(target, target);
//         remove(target);
//     }
// }

// DaybreakEffect::DaybreakEffect()
//     : LastingEffect("Daybreak", "Restore HP/MP on odd turns", EffectTag::MP_GAIN, -1, true, true, true) {}

// std::shared_ptr<Effect> DaybreakEffect::clone() const {
//     return std::make_shared<DaybreakEffect>();
// }

// bool DaybreakEffect::onTurnStart(Unit* target) {
//   if (target->getTurnCount() % 2 == 1) {
//     auto heal = std::make_shared<HPGainEffect>("Daybreak Heal", "Heal 15% HP", 15, true);
//     auto mp = std::make_shared<MPGainEffect>("Daybreak Mana", "Restore 15% MP", 15);
//     heal->apply(nullptr, target);
//     mp->apply(nullptr, target);
//   }
//   return true; //ambil turn
// }

// NightfallEffect::NightfallEffect()
//     : LastingEffect("Nightfall", "Weaken enemies + MP regen on even turns", EffectTag::MP_GAIN, -1, true, true, true) {}

// std::shared_ptr<Effect> NightfallEffect::clone() const {
//     return std::make_shared<NightfallEffect>();
// }

// bool NightfallEffect::onTurnStart(Unit* target) {
//     if (target->getTurnCount() % 2 == 0) {
//         auto str = std::make_shared<StrengthenEffect>("Nightfall Strength", "Add Int", -1, false, true, 1.5);
//         auto mp = std::make_shared<MPGainEffect>("Nightfall Mana", "Restore 15% MP", 15);
//         str->apply(nullptr, target);
//         mp->apply(nullptr, target);
//     }
//     return true; //ambil turn
// }