#pragma once

#include "effect/Effect.hpp"


class Unit;

class LastingEffect : public Effect {
    protected:
        int duration;
        int remainingDuration;
        int stack = 1;
        int priority = 0; // Priority of the effect in the queue (higher priority effects are applied first)
        bool isImmutable;

    public:
    LastingEffect(std::string name, std::string description, EffectTag effectTag, int duration, bool isPhysical, bool isBuff, bool isImmutable);
    virtual ~LastingEffect() override;

    virtual std::shared_ptr<Effect> clone() const override;

    void decrementDuration();
    int getRemainingDuration() { return remainingDuration; };
    bool isExpired() const;
    virtual void apply(Unit* caster, Unit* target);
    int getStack() { return stack; };
    int getPriority() { return priority; };
    void onEffectDispersed(Unit* target, bool isPurify);
    /**
     * @brief Removes this effect from the target unit.
     * 
     * This method is called when the effect is expired at the start of a unit's turn, 
     * is manually dispelled, or otherwise needs to be removed. 
     * It should ONLY reverse any changes made to the target (e.g., revert stat changes, end visual indicators).
     * Removal from unit's activeEffects HAS TO BE DONE by the unit itself at the start of its turn.
     * 
     * @param target The unit from which the effect is being removed.
     */
    virtual void remove(Unit* target);
    
    /**
     * @brief Called at the start of the target unit's turn.
     * 
     * This method allows the effect to apply its behavior (such as damage over time, healing, buff refresh, etc.)
     * when the target's turn begins. Typically used by effects like poison, regeneration, or temporary buffs.
     * 
     * @param target The unit whose turn has started.
     */
    virtual bool onTurnStart(Unit* target);

    /**
     * @brief Called at the end of the target unit's turn.
     * 
     * This method allows the effect to apply its behavior (such as damage over time, healing, buff refresh, etc.)
     * when the target's turn ends. Typically used by effects like doom.
     * 
     * @param target The unit whose turn has started.
     */
    virtual void onTurnEnd(Unit* target);
    
    /**
     * @brief Allows the effect to modify the damage a unit receives.
     * 
     * This method is called whenever the unit takes damage.
     * The effect can adjust (increase, reduce, or nullify) the incoming damage.
     * 
     * @param caster The unit causing the damage.
     * @param target The unit receiving the damage.
     * @param damage The original damage amount before modifications.
     * @return The final damage amount after the effect's modification.
     */
    virtual int onDamageTaken(Unit* caster, Unit* target, int damage, bool isPhysical);

    /**
     * @brief Allows the effect to modify the damage a unit deals.
     * 
     * This method is called whenever the unit deals damage.
     * The effect can adjust (increase, reduce, or nullify) the outgoing damage.
     * 
     * @param caster The unit causing the damage.
     * @param target The unit receiving the damage.
     * @param damage The original damage amount before modifications.
     * @return The final damage amount after the effect's modification.
     */
    virtual int onDamageGiven(Unit* caster, Unit* target, int damage, bool isPhysical);

    /**
     * @brief Allows the effect to control whether another effect can be applied to the unit.
     * 
     * This method is called when the unit is about to receive a new effect.
     * It can allow or deny the application of the incoming effect.
     * 
     * @param target The unit that is about to receive the new effect.
     * @param effect The incoming effect that is trying to apply.
     * @return true to allow the effect to be applied, false to deny it.
     */
    virtual bool onEffectTaken(Unit* target, std::shared_ptr<Effect> effect);

    /**
     * @brief Allows the effect to modify the heal amount a unit receives.
     * 
     * This method is called whenever the unit takes heal.
     * The effect can adjust (increase, reduce, or nullify) the incoming heal.
     * 
     * @param caster The unit casting heal.
     * @param target The unit receiving the heal.
     * @param damage The original heal amount before modifications.
     * @return The final heal amount after the effect's modification.
     */
    virtual int onHealTaken(Unit* caster, Unit* target, int healAmount);

/**
     * @brief Modify the outgoing damage multiplier caused by the unit
     * 
     * @param caster The attacker
     * @param baseMultiplier Multiplier before modification
     * @return Modified multiplier
     */
    virtual float modifyOutgoingMultiplier(Unit* caster, float baseMultiplier) const;

    /**
     * @brief Called on successful skill hit
     * 
     * @param caster The attacker
     * @param target The target
     */
    virtual void onSuccessfulSkillHit(Unit* caster, Unit* target);
};