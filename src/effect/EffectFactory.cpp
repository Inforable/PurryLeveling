// #include "effect/EffectFactory.hpp"

// // Include all effect header files
// // Instant Effects
// #include "effect/instant/BashEffect.hpp"
// #include "effect/instant/DisperseEffect.hpp"
// #include "effect/instant/HPGainEffect.hpp"
// #include "effect/instant/HPStealEffect.hpp"
// #include "effect/instant/InstantDeathEffect.hpp"
// #include "effect/instant/MPDamageEffect.hpp"
// #include "effect/instant/MPGainEffect.hpp"
// #include "effect/instant/MPStealEffect.hpp"
// #include "effect/instant/SpecialExecuteEffect.hpp"

// // Lasting Effects
// #include "effect/lasting/BlindEffect.hpp"
// #include "effect/lasting/BlockBoostEffect.hpp"
// #include "effect/lasting/BurnEffect.hpp"
// #include "effect/lasting/CritChanceEffect.hpp"
// #include "effect/lasting/DaybreakEffect.hpp"
// #include "effect/lasting/DecayEffect.hpp"
// #include "effect/lasting/DodgeUpEffect.hpp"
// #include "effect/lasting/DoomEffect.hpp"
// #include "effect/lasting/FatedEffect.hpp"
// #include "effect/lasting/HiddenEffect.hpp"
// #include "effect/lasting/ImmortalityEffect.hpp"
// #include "effect/lasting/ImmunityEffect.hpp"
// #include "effect/lasting/InstantDeathShieldEffect.hpp"
// #include "effect/lasting/NightfallEffect.hpp"
// #include "effect/lasting/PoisonEffect.hpp"
// #include "effect/lasting/ProtectionEffect.hpp"
// #include "effect/lasting/RiposteEffect.hpp"
// #include "effect/lasting/SleepEffect.hpp"
// #include "effect/lasting/SlowEffect.hpp"
// #include "effect/lasting/SpeedUpEffect.hpp"
// #include "effect/lasting/StrengthenEffect.hpp"
// #include "effect/lasting/StunEffect.hpp"
// #include "effect/lasting/TauntEffect.hpp"
// #include "effect/lasting/VulnerableEffect.hpp"
// #include "effect/lasting/WeakenEffect.hpp"

// #include <iostream>
// #include <algorithm>

// std::shared_ptr<Effect> EffectFactory::create(const std::string& effectName) {
//     // Convert to lowercase for case-insensitive comparison
//     std::string name = effectName;
//     std::transform(name.begin(), name.end(), name.begin(), ::tolower);
    
//     // Instant Effects
//     if (name == "bash") return createBashEffect();
//     if (name == "disperse") return createDisperseEffect();
//     if (name == "hpgain") return createHPGainEffect();
//     if (name == "hpsteal") return createHPStealEffect();
//     if (name == "instantdeath") return createInstantDeathEffect();
//     if (name == "mpdamage") return createMPDamageEffect();
//     if (name == "mpgain") return createMPGainEffect();
//     if (name == "mpsteal") return createMPStealEffect();
//     if (name == "specialexecute") return createSpecialExecuteEffect();
    
//     // Lasting Effects
//     if (name == "blind") return createBlindEffect();
//     if (name == "blockboost") return createBlockBoostEffect();
//     if (name == "burn") return createBurnEffect();
//     if (name == "critchance") return createCritChanceEffect();
//     if (name == "daybreak") return createDaybreakEffect();
//     if (name == "decay") return createDecayEffect();
//     if (name == "dodgeup") return createDodgeUpEffect();
//     if (name == "doom") return createDoomEffect();
//     if (name == "fated") return createFatedEffect();
//     if (name == "hidden") return createHiddenEffect();
//     if (name == "immortality") return createImmortalityEffect();
//     if (name == "immunity") return createImmunityEffect();
//     if (name == "instantdeathshield") return createInstantDeathShieldEffect();
//     if (name == "nightfall") return createNightfallEffect();
//     if (name == "poison") return createPoisonEffect();
//     if (name == "protection") return createProtectionEffect();
//     if (name == "riposte") return createRiposteEffect();
//     if (name == "sleep") return createSleepEffect();
//     if (name == "slow") return createSlowEffect();
//     if (name == "speedup") return createSpeedUpEffect();
//     if (name == "strengthen") return createStrengthenEffect();
//     if (name == "stun") return createStunEffect();
//     if (name == "taunt") return createTauntEffect();
//     if (name == "vulnerable") return createVulnerableEffect();
//     if (name == "weaken") return createWeakenEffect();
    
//     std::cerr << "Unknown effect: " << effectName << std::endl;
//     return nullptr;
// }

// std::vector<std::shared_ptr<Effect>> EffectFactory::createMultiple(const std::vector<std::string>& effectNames) {
//     std::vector<std::shared_ptr<Effect>> effects;
//     for (const auto& name : effectNames) {
//         auto effect = create(name);
//         if (effect) {
//             effects.push_back(effect);
//         }
//     }
//     return effects;
// }

// // Implementation of individual effect creation methods
// // Instant Effects
// std::shared_ptr<Effect> EffectFactory::createBashEffect() {
//     return std::make_shared<BashEffect>();
// }

// std::shared_ptr<Effect> EffectFactory::createDisperseEffect() {
//     return std::make_shared<DisperseEffect>();
// }

// std::shared_ptr<Effect> EffectFactory::createHPGainEffect() {
//     return std::make_shared<HPGainEffect>(20); // Example parameter
// }

// std::shared_ptr<Effect> EffectFactory::createHPStealEffect() {
//     return std::make_shared<HPStealEffect>(15); // Example parameter
// }

// std::shared_ptr<Effect> EffectFactory::createInstantDeathEffect() {
//     return std::make_shared<InstantDeathEffect>();
// }

// std::shared_ptr<Effect> EffectFactory::createMPDamageEffect() {
//     return std::make_shared<MPDamageEffect>(15); // Example parameter
// }

// std::shared_ptr<Effect> EffectFactory::createMPGainEffect() {
//     return std::make_shared<MPGainEffect>(20); // Example parameter
// }

// std::shared_ptr<Effect> EffectFactory::createMPStealEffect() {
//     return std::make_shared<MPStealEffect>(10); // Example parameter
// }

// std::shared_ptr<Effect> EffectFactory::createSpecialExecuteEffect() {
//     return std::make_shared<SpecialExecuteEffect>();
// }

// // Lasting Effects
// std::shared_ptr<Effect> EffectFactory::createBlindEffect() {
//     return std::make_shared<BlindEffect>(2); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createBlockBoostEffect() {
//     return std::make_shared<BlockBoostEffect>(3); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createBurnEffect() {
//     return std::make_shared<BurnEffect>(3); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createCritChanceEffect() {
//     return std::make_shared<CritChanceEffect>(3, 0.15f); // Example duration and chance
// }

// std::shared_ptr<Effect> EffectFactory::createDaybreakEffect() {
//     return std::make_shared<DaybreakEffect>(4); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createDecayEffect() {
//     return std::make_shared<DecayEffect>(3); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createDodgeUpEffect() {
//     return std::make_shared<DodgeUpEffect>(3, 0.2f); // Example duration and amount
// }

// std::shared_ptr<Effect> EffectFactory::createDoomEffect() {
//     return std::make_shared<DoomEffect>(5); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createFatedEffect() {
//     return std::make_shared<FatedEffect>(); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createHiddenEffect() {
//     return std::make_shared<HiddenEffect>(2); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createImmortalityEffect() {
//     return std::make_shared<ImmortalityEffect>(1); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createImmunityEffect() {
//     return std::make_shared<ImmunityEffect>(2); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createInstantDeathShieldEffect() {
//     return std::make_shared<InstantDeathShieldEffect>(3); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createNightfallEffect() {
//     return std::make_shared<NightfallEffect>(4); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createPoisonEffect() {
//     return std::make_shared<PoisonEffect>(3); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createProtectionEffect() {
//     return std::make_shared<ProtectionEffect>(2); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createRiposteEffect() {
//     return std::make_shared<RiposteEffect>(2); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createSleepEffect() {
//     return std::make_shared<SleepEffect>(2); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createSlowEffect() {
//     return std::make_shared<SlowEffect>(2); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createSpeedUpEffect() {
//     return std::make_shared<SpeedUpEffect>(3); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createStrengthenEffect() {
//     return std::make_shared<StrengthenEffect>(3); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createStunEffect() {
//     return std::make_shared<StunEffect>(1); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createTauntEffect() {
//     return std::make_shared<TauntEffect>(2); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createVulnerableEffect() {
//     return std::make_shared<VulnerableEffect>(2); // Example duration
// }

// std::shared_ptr<Effect> EffectFactory::createWeakenEffect() {
//     return std::make_shared<WeakenEffect>(3); // Example duration
// }