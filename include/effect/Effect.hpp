#ifndef _EFFECT_H
#define _EFFECT_H

#include <string>

class Unit; // forward declaration

class Effect {
    protected:
        std::string name;
        std::string description;
        bool isPhysical = true;
        bool isBuff = true; // Effect is a buff or debuff

    public:
        Effect(std::string name, std::string description, bool isPhysical, bool isBuff);
        virtual ~Effect();

        std::string getName() const { return name;};
        std::string getDescription() const { return description;};
        bool getIsPhysical() const;
        bool getIsBuff() const;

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