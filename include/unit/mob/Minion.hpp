#pragma once

#include "unit/Unit.hpp"
#include "item/Item.hpp"
#include "util/RandomHelper.hpp"

#include <vector>
#include <memory>

/**
 * @brief Represents a temporary summoned unit controlled by another Unit (summoner).
 * 
 * Minions are spawned by certain skills and last for a limited number of turns.
 * Their stats (HP, damage, speed) are derived from the summoner’s INT and SPD.
 * 
 * Minion behavior is determined by its `type`:
 * 
 * Type 1: 50% INT HP, 50% INT DMG, 50% SPD, 2-turn duration  
 * Type 2: 50% INT HP, 100% INT DMG, 100% SPD, 2-turn duration  
 * Type 3: Same as type 2, but explodes on death, dealing 100% INT to all enemies  
 * Type 4: 100% INT HP, 100% INT DMG, 50% SPD, 2-turn duration  
 */
class Minion : public Unit
{
private:
    int type = 1; ///< Type of minion variant, determining stats and special behavior

public:
    /**
     * @brief Constructs a minion with the given type and a reference to its summoner.
     * 
     * @param summoner The Unit that summoned this minion.
     * @param type The type of minion (1 to 4), which determines its stats and behavior.
     */
    Minion(Unit* summoner, int type);

    /**
     * @brief Destructor for cleanup.
     */
    ~Minion() override;

    /**
     * @brief Executes the minion's attack behavior.
     * 
     * @param target The Unit to attack.
     */
    void attack(Unit *target) override;

    bool onTurnStart() override;

    void setDoom(int duration);
};
