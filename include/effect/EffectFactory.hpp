// #ifndef _EFFECT_FACTORY_HPP
// #define _EFFECT_FACTORY_HPP

// #include <memory>
// #include <string>
// #include <vector>
// #include "effect/Effect.hpp"
// #include "effect/LastingEffect.hpp"

// // Forward declarations
// // Instant Effects
// class BashEffect;
// class DisperseEffect;
// class HPGainEffect;
// class HPStealEffect;
// class InstantDeathEffect;
// class MPDamageEffect;
// class MPGainEffect;
// class MPStealEffect;
// class SpecialExecuteEffect;

// // Lasting Effects
// class BlindEffect;
// class BlockBoostEffect;
// class BurnEffect;
// class CritChanceEffect;
// class DaybreakEffect;
// class DecayEffect;
// class DodgeUpEffect;
// class DoomEffect;
// class FatedEffect;
// class HiddenEffect;
// class ImmortalityEffect;
// class ImmunityEffect;
// class InstantDeathShieldEffect;
// class NightfallEffect;
// class PoisonEffect;
// class ProtectionEffect;
// class RiposteEffect;
// class SleepEffect;
// class SlowEffect;
// class SpeedUpEffect;
// class StrengthenEffect;
// class StunEffect;
// class TauntEffect;
// class VulnerableEffect;
// class WeakenEffect;

// class EffectFactory {
// public:
//     /**
//      * Creates an effect based on the provided effect name
//      * @param effectName The name of the effect to create
//      * @return A shared pointer to the created effect, or nullptr if not found
//      */
//     static std::shared_ptr<Effect> create(const std::string& effectName);
    
//     /**
//      * Creates multiple effects from a list of effect names
//      * @param effectNames List of effect names to create
//      * @return Vector of created effect shared pointers
//      */
//     static std::vector<std::shared_ptr<Effect>> createMultiple(const std::vector<std::string>& effectNames);

// private:
//     // Instant Effect creation methods
//     static std::shared_ptr<Effect> createBashEffect();
//     static std::shared_ptr<Effect> createDisperseEffect();
//     static std::shared_ptr<Effect> createHPGainEffect();
//     static std::shared_ptr<Effect> createHPStealEffect();
//     static std::shared_ptr<Effect> createInstantDeathEffect();
//     static std::shared_ptr<Effect> createMPDamageEffect();
//     static std::shared_ptr<Effect> createMPGainEffect();
//     static std::shared_ptr<Effect> createMPStealEffect();
//     static std::shared_ptr<Effect> createSpecialExecuteEffect();
    
//     // Lasting Effect creation methods
//     static std::shared_ptr<Effect> createBlindEffect();
//     static std::shared_ptr<Effect> createBlockBoostEffect();
//     static std::shared_ptr<Effect> createBurnEffect();
//     static std::shared_ptr<Effect> createCritChanceEffect();
//     static std::shared_ptr<Effect> createDaybreakEffect();
//     static std::shared_ptr<Effect> createDecayEffect();
//     static std::shared_ptr<Effect> createDodgeUpEffect();
//     static std::shared_ptr<Effect> createDoomEffect();
//     static std::shared_ptr<Effect> createFatedEffect();
//     static std::shared_ptr<Effect> createHiddenEffect();
//     static std::shared_ptr<Effect> createImmortalityEffect();
//     static std::shared_ptr<Effect> createImmunityEffect();
//     static std::shared_ptr<Effect> createInstantDeathShieldEffect();
//     static std::shared_ptr<Effect> createNightfallEffect();
//     static std::shared_ptr<Effect> createPoisonEffect();
//     static std::shared_ptr<Effect> createProtectionEffect();
//     static std::shared_ptr<Effect> createRiposteEffect();
//     static std::shared_ptr<Effect> createSleepEffect();
//     static std::shared_ptr<Effect> createSlowEffect();
//     static std::shared_ptr<Effect> createSpeedUpEffect();
//     static std::shared_ptr<Effect> createStrengthenEffect();
//     static std::shared_ptr<Effect> createStunEffect();
//     static std::shared_ptr<Effect> createTauntEffect();
//     static std::shared_ptr<Effect> createVulnerableEffect();
//     static std::shared_ptr<Effect> createWeakenEffect();
// };

// #endif // _EFFECT_FACTORY_HPP