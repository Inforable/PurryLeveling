#ifndef BATTLE_OBSERVER_HPP
#define BATTLE_OBSERVER_HPP
#include <string>
#include <memory>

class Unit;       // Forward declaration
class Effect;     // Forward declaration

class BattleObserver {
public:
    /**
     * @brief Triggered when a skill is used by a unit.
     * @param skillName The name of the skill used.
     * @param user The unit who used the skill.
     * @param target The target unit.
     */
    virtual void onSkillUsed(const std::string& skillName, Unit* user, Unit* target) = 0;

    /**
     * @brief Triggered when damage is dealt to a unit.
     * @param damage The amount of damage dealt.
     * @param target The unit that took damage.
     */
    virtual void onDamageDealt(int damage, Unit* target) = 0;

    /**
     * @brief Triggered at the start of a unit's turn.
     * @param currentTurnCharacter The unit whose turn is starting.
     */
    virtual void onTurnStart(Unit* currentTurnCharacter) = 0;

    /**
     * @brief Triggered at the end of a unit's turn.
     * @param currentTurnCharacter The unit whose turn is ending.
     */
    virtual void onTurnEnd(Unit* currentTurnCharacter) = 0;

    /**
     * @brief Triggered when a battle ends.
     * @param won Whether the player/team won the battle.
     */
    virtual void onBattleEnded(bool won) = 0;

    /**
     * @brief Triggered when a unit dies.
     * @param unit The unit that has died.
     */
    virtual void onUnitDead(Unit* unit) = 0;

    /**
     * @brief Triggered when an effect is activated on a unit.
     * @param host The unit hosting the effect.
     * @param effect The effect being activated.
     */
    virtual void onEffectActivated(Unit* host, std::shared_ptr<Effect> effect) = 0;

    /**
     * @brief Triggered when an effect is first applied to a unit.
     * @param host The unit receiving the effect.
     * @param effect The effect being applied.
     */
    virtual void onEffectApplied(Unit* host, std::shared_ptr<Effect> effect) = 0;

    /**
     * @brief Triggered when a basic (non-skill) attack is used.
     * @param attacker The unit performing the attack.
     * @param target The unit being attacked.
     */
    virtual void onBasicAttack(Unit* attacker, Unit* target) = 0;

    /**
     * @brief Triggered when an attack or skill misses its target.
     * @param attacker The unit that performed the action.
     * @param target The intended target.
     */
    virtual void onMissedAttack(Unit* attacker, Unit* target) = 0;

    /**
     * @brief Triggered when a critical hit occurs.
     * @param attacker The unit landing the critical hit.
     * @param target The unit taking the critical hit.
     * @param damage The damage dealt.
     */
    virtual void onCriticalHit(Unit* attacker, Unit* target, int damage) = 0;

    /**
     * @brief Triggered when healing is applied.
     * @param healer The unit applying the heal.
     * @param target The unit receiving the heal.
     * @param amount The amount of HP restored.
     */
    virtual void onHeal(Unit* healer, Unit* target, int amount) = 0;

    /**
     * @brief Triggered when an effect wears off.
     * @param host The unit that had the effect.
     * @param effect The effect that expired.
     */
    virtual void onEffectExpired(Unit* host, std::shared_ptr<Effect> effect) = 0;

    /**
     * @brief Triggered when a unit resists or is immune to an effect.
     * @param target The unit resisting the effect.
     * @param effect The effect that was resisted.
     */
    virtual void onEffectResisted(Unit* target, std::shared_ptr<Effect> effect) = 0;

    /**
     * @brief Triggered when mana changes on a unit.
     * @param unit The unit whose mana changed.
     * @param delta The amount of change (positive or negative).
     */
    virtual void onManaChange(Unit* unit, int delta) = 0;

    /**
     * @brief Triggered when HP changes outside of direct damage or healing (e.g., regen).
     * @param unit The unit whose HP changed.
     * @param delta The amount of change (positive or negative).
     */
    virtual void onHPChange(Unit* unit, int delta) = 0;

    /**
     * @brief Triggered when a unit is summoned (e.g., by a Necromancer).
     * @param summoner The unit that summoned.
     * @param summon The unit that was summoned.
     */
    virtual void onSummon(Unit* summoner, Unit* summon) = 0;

    /**
     * @brief Triggered when a unit is revived (resurrected).
     * @param unit The unit that was revived.
     */
    virtual void onUnitRevived(Unit* unit) = 0;

    /**
     * @brief General-purpose log for messages or actions.
     * @param message The log message.
     */
    virtual void onLogEvent(const std::string& message) = 0;
    virtual ~BattleObserver() = default;
};

#endif
