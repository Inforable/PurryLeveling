#ifndef _EFFECT_H
#define _EFFECT_H

#include <string>
#include <memory>

class Unit;

enum class EffectTag {
    DISPERSE,
    HP_GAIN,
    INSTANT_DEATH,
    MP_DRAIN,
    MP_GAIN,
    MP_STEAL,
    POISON,
    FATED,
    DOOM,
    VULNERABLE,
    PROTECTION,
    SPEED_UP,
    SLOW,
    CRIT_CHANCE,
    DECAY,
    SLEEP,
    STUN,
    BLIND,
    IMMUNITY,
    WEAKEN,
    HIDDEN,
    DODGE,
    STRENGTHEN,
    BLOCK_BOOST,
    TAUNT,
    HP_STEAL,
    BASH,
    ENLIGHTENED,
    IMMORTALITY,
    BURN,
    MP_DAMAGE,
    SOLAR_ECLIPSE,
    LUNAR_ECLIPSE,
    DAYBREAK,
    NIGHTFALL,
    EXECUTE     //Punya Assassin
};

class Effect {
    protected:
        std::string name;
        std::string description;
        EffectTag effectTag;
        bool isPhysical = true;
        bool isBuff = true; // Effect is a buff or debuff

    public:
        Effect(std::string name, std::string description, EffectTag effectTag, bool isPhysical, bool isBuff);
        virtual ~Effect();
        virtual std::shared_ptr<Effect> clone() const = 0;

        std::string getName() const;
        std::string getDescription() const;
        bool getIsPhysical() const;
        bool getIsBuff() const;
        EffectTag getEffectTag() const;

        /**
         * @brief Applies this effect to the target unit.
         * 
         * This method defines what happens when the effect is initially applied to a unit,
         * such as modifying stats, applying conditions, or triggering visual/auditory cues.
         * 
         * @param caster The unit that applied the effect (can be nullptr if no caster).
         * @param target The unit receiving the effect.
         */
        virtual void apply(Unit* caster, Unit* target) = 0;
};

#endif