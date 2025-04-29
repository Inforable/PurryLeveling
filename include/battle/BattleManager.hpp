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
    std::vector<Unit*> enemyUnits;          // Enemy-side units
    Unit* currentUnit = nullptr;                     // Tracks whose turn it is
    bool battleOver = false;                // Battle end condition
    BattleManager() = default;
    BattleManager(const BattleManager&) = delete; // Prevent copying
    BattleManager& operator=(const BattleManager&) = delete; // Prevent assignment
    
public:
    BattleManager(std::vector<Unit*> playerUnits, std::vector<Unit*> enemyUnits);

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

    // Get all units from the enemy's side
    const std::vector<Unit*>& getEnemyUnits() const { return enemyUnits; }
};
