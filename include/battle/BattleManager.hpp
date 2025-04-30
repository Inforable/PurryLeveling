#pragma once
#include <vector>
#include <string>
#include <algorithm>
#include "battle/BattleObserver.hpp"
//#include "Unit.hpp"

// BattleManager is responsible for controlling the flow of battle,
// notifying observers about important events, and managing turn order.
class BattleManager {
private:
    std::vector<BattleObserver*> observers; // List of observers subscribed to battle events
    std::vector<Unit*> units;
    std::vector<Unit*> playerUnits;         // Player-side units
    std::vector<Unit*> mobUnits;          // Enemy-side units
    Unit* currentUnit = nullptr;                     // Tracks whose turn it is
    bool battleOver = false;                // Battle end condition
    BattleManager() = default;
    BattleManager(const BattleManager&) = delete; // Prevent copying
    BattleManager& operator=(const BattleManager&) = delete; // Prevent assignment
    
public:
    BattleManager(std::vector<Unit*> playerUnits, std::vector<Unit*> mobUnits);

    // Attach an observer to receive battle event notifications
    void addObserver(BattleObserver* observer);

    // Detach an observer from receiving further notifications
    void removeObserver(BattleObserver* observer);

    // Notify observers when a skill is used
    void notifySkillUsed(const std::string& skillName, Unit* user, Unit* target);

    // Notify observers when damage is dealt to a target
    void notifyDamageDealt(int damage, Unit* target);

    // Notify observers when a unit starts its turn
    void notifyTurnStart(Unit* currentTurnCharacter);

    // Notify observers when a unit ends its turn
    void notifyTurnEnd(Unit* currentTurnCharacter);

    // Notify observers when the battle ends (won = true if player wins)
    void notifyBattleEnded(bool won);

    // Notify observers when a new unit is added to the game
    void notifyUnitAdded(Unit* newUnit);

    // Notify observers when a new unit is dead
    void notifyUnitDead(Unit* deadUnit);

    // Notify observers when an effect is activated
    void notifyEffectActivated(Unit* host, std::shared_ptr<Effect> effect);

    // Notify observers when an effect is succesfully applied
    void notifyEffectApplied(Unit* host, std::shared_ptr<Effect> effect);

    
    // Notify observers when a basic attack is used
    void notifyBasicAttack(Unit* attacker, Unit* target);

    // Notify observers when an attack misses its target
    void notifyMissedAttack(Unit* attacker, Unit* target);

    // Notify observers when a critical hit occurs
    void notifyCriticalHit(Unit* attacker, Unit* target, int damage);

    // Notify observers when healing is applied
    void notifyHeal(Unit* healer, Unit* target, int amount);

    // Notify observers when an effect expires
    void notifyEffectExpired(Unit* host, std::shared_ptr<Effect> effect);

    // Notify observers when an effect is resisted
    void notifyEffectResisted(Unit* target, std::shared_ptr<Effect> effect);

    // Notify observers when mana changes
    void notifyManaChange(Unit* unit, int delta);

    // Notify observers when HP changes outside of direct damage or healing (e.g., regen)
    void notifyHPChange(Unit* unit, int delta);

    // Notify observers when a unit is summoned
    void notifySummon(Unit* summoner, Unit* summon);

    // Notify observers when a unit is revived
    void notifyUnitRevived(Unit* unit);

    // Start the battle and initialize turn order
    void startBattle();

    // Check if the battle has ended (all enemies defeated, or all players defeated)
    bool isBattleOver();

    // Determine the outcome of the battle (win or lose)
    bool checkBattleOutcome();

    // Add a unit (player character or enemy) to the battle
    void addUnit(Unit* unit, bool isPlayerUnit);

    // Advance the next turn, considering the action points
    void nextTurn();



    // Get all units from the player's side
    const std::vector<Unit*>& getPlayerUnits() const { return playerUnits; }

    // Get all units from the mob's side
    const std::vector<Unit*>& getMobUnits() const { return mobUnits; }
};
