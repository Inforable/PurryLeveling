#pragma once

#include "battle/BattleObserver.hpp"
#include <memory>
#include <string>

/**
 * @brief CLI-based implementation of BattleObserver.
 * Outputs battle events to the command line.
 */
class CLIObserver : public BattleObserver {
public:
    /**
     * @brief Called when a skill is used.
     * @param skillName The name of the skill.
     * @param user The unit using the skill.
     * @param target The unit targeted by the skill.
     */
    void onSkillUsed(const std::string& skillName, Unit* user, Unit* target) override;

    /**
     * @brief Called when damage is dealt to a unit.
     * @param damage The amount of damage dealt.
     * @param target The unit that received the damage.
     */
    void onDamageDealt(int damage, Unit* target) override;

    /**
     * @brief Called when a unit's turn starts.
     * @param currentTurnCharacter The unit whose turn it is.
     */
    void onTurnStart(Unit* currentTurnCharacter) override;

    /**
     * @brief Called when a unit's turn ends.
     * @param currentTurnCharacter The unit whose turn it is.
     */
    void onTurnEnd(Unit* currentTurnCharacter) override;

    /**
     * @brief Called when the battle ends.
     * @param won True if the player won, false otherwise.
     */
    void onBattleEnded(bool won) override;

    /**
     * @brief Called when a unit dies.
     * @param unit The unit that died.
     */
    void onUnitDead(Unit* unit) override;

    /**
     * @brief Called when an effect activates on a unit.
     * @param host The unit hosting the effect.
     * @param effect The effect that activated.
     */
    void onEffectActivated(Unit* host, std::shared_ptr<Effect> effect) override;

    /**
     * @brief Called when an effect is applied to a unit.
     * @param host The unit receiving the effect.
     * @param effect The effect being applied.
     */
    void onEffectApplied(Unit* host, std::shared_ptr<Effect> effect) override;

    /**
     * @brief Called when a basic attack is executed.
     * @param attacker The unit performing the attack.
     * @param target The target of the attack.
     */
    void onBasicAttack(Unit* attacker, Unit* target) override;

    /**
     * @brief Called when an attack misses.
     * @param attacker The unit that missed.
     * @param target The target that avoided the attack.
     */
    void onMissedAttack(Unit* attacker, Unit* target) override;

    /**
     * @brief Called when a critical hit occurs.
     * @param attacker The attacker.
     * @param target The target hit.
     * @param damage The amount of critical damage dealt.
     */
    void onCriticalHit(Unit* attacker, Unit* target, int damage) override;

    /**
     * @brief Called when a healing effect occurs.
     * @param healer The unit performing the healing.
     * @param target The unit being healed.
     * @param amount Amount of HP restored.
     */
    void onHeal(Unit* healer, Unit* target, int amount) override;

    /**
     * @brief Called when an effect expires from a unit.
     * @param host The unit the effect expired from.
     * @param effect The effect that expired.
     */
    void onEffectExpired(Unit* host, std::shared_ptr<Effect> effect) override;

    /**
     * @brief Called when a unit resists an effect.
     * @param target The unit that resisted the effect.
     * @param effect The effect that was resisted.
     */
    void onEffectResisted(Unit* target, std::shared_ptr<Effect> effect) override;

    /**
     * @brief Called when a unit's mana changes.
     * @param unit The affected unit.
     * @param delta The change in mana (positive or negative).
     */
    void onManaChange(Unit* unit, int delta) override;

    /**
     * @brief Called when a unit's HP changes.
     * @param unit The affected unit.
     * @param delta The change in HP (positive or negative).
     */
    void onHPChange(Unit* unit, int delta) override;

    /**
     * @brief Called when a summon occurs.
     * @param summoner The summoning unit.
     * @param summon The unit that was summoned.
     */
    void onSummon(Unit* summoner, Unit* summon) override;

    /**
     * @brief Called when a unit is revived.
     * @param unit The unit that was revived.
     */
    void onUnitRevived(Unit* unit) override;

    /**
     * @brief Called for general log messages.
     * @param message The message to log.
     */
    void onLogEvent(const std::string& message) override;
};
