#include "battle/BattleManager.hpp"
#include "unit/Unit.hpp"
#include <iostream>


BattleManager::BattleManager(std::vector<Unit*> playerUnits, std::vector<Unit*> enemyUnits) 
    : playerUnits(playerUnits), enemyUnits(enemyUnits) {
    units.insert(units.end(), playerUnits.begin(), playerUnits.end());
    units.insert(units.end(), enemyUnits.begin(), enemyUnits.end());
}
void BattleManager::addObserver(BattleObserver* observer) {
    observers.push_back(observer);
}

void BattleManager::removeObserver(BattleObserver* observer) {
    observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
}

void BattleManager::notifySkillUsed(const std::string& skillName, Unit* user, Unit* target) {
    for (BattleObserver* observer : observers) {
        observer->onSkillUsed(skillName, user, target);
    }
}

void BattleManager::notifyDamageDealt(int damage, Unit* target) {
    for (BattleObserver* observer : observers) {
        observer->onDamageDealt(damage, target);
    }
}

void BattleManager::notifyTurnStart(Unit* currentTurnCharacter) {
    for (BattleObserver* observer : observers) {
        observer->onTurnStart(currentTurnCharacter);
    }
}

void BattleManager::notifyTurnEnd(Unit* currentTurnCharacter) {
    for (BattleObserver* observer : observers) {
        observer->onTurnEnd(currentTurnCharacter);
    }
}

void BattleManager::notifyBattleEnded(bool won) {
    for (BattleObserver* observer : observers) {
        observer->onBattleEnded(won);
    }
}

void BattleManager::notifyUnitDead(Unit* unit) {
    for (BattleObserver* observer : observers) {
        observer->onUnitDead(unit);
    }
}

void BattleManager::startBattle() {
    for (auto unit : units) {
        unit->setBattleManager(this);
    }
    // Start the battle loop
    std::cout << "BATTLE DIMULAI" << std::endl;
        while (!battleOver) {
            // Advance next turn
            nextTurn(); // Advance the turn for the current unit
            if (currentUnit) {
                std::cout << "Membroadcast ke " << observers.size() << " observers bahwa turn dimulai" << std::endl;
                notifyTurnStart(currentUnit);

                std::cout << "Unicast ke " << currentUnit->getName() << std::endl;
                currentUnit->onTurnStart();

                std::cout << "Membroadcast ke " << observers.size() << " observers bahwa turn selesai" << std::endl;
                
                notifyTurnEnd(currentUnit);
                
                std::cout << "Unicast ke " << currentUnit->getName() << std::endl;
                currentUnit->onTurnEnd();
            }
            // Check if the battle is over
            if (isBattleOver()) {
                bool won = checkBattleOutcome(); // Check if the battle is over and determine the outcome
                notifyBattleEnded(won); // Notify observers about the battle outcome
                break; // Exit the loop if the battle is over
            }
        }
}

bool BattleManager::isBattleOver() {
    // Check if all units on the player's side are dead
    bool allPlayerDead = std::all_of(playerUnits.begin(), playerUnits.end(), [](Unit* unit) {
        return unit->isDead();
    });

    // Check if all units on the enemy's side are dead
    bool allEnemyDead = std::all_of(enemyUnits.begin(), enemyUnits.end(), [](Unit* unit) {
        return unit->isDead();
    });

    if (allPlayerDead || allEnemyDead) {
        battleOver = true; // Battle is over
        return true;
    }

    return false;
}


bool BattleManager::checkBattleOutcome() {
    // Check if all units on either side are defeated
    if (playerUnits.empty()) {
        battleOver = true; // Player has lost
        return false;
    }
    if (enemyUnits.empty()) {
        battleOver = true; // Player has won
        return true;
    }
    return false;
}

void BattleManager::addUnit(Unit* character, bool isPlayerUnit) {
    units.push_back(character);
    if (isPlayerUnit) {
        playerUnits.push_back(character);
    } else {
        enemyUnits.push_back(character);
    }
}

void BattleManager::nextTurn() {
    std::cout << "giliran selanjutnya!" << std::endl;

    // Reset the turn count for current unit to 0
    if (currentUnit) currentUnit->resetTurnCount();

    // Calculate ticks needed
    Unit* nextUnit = nullptr;
    float minTicksNeeded = 9999999.f;
    for (auto* unit : units) {
        if (unit->isDead()) continue;
        int spd = unit->getEffectiveStats().getSPD(); 
        float ticksNeeded = static_cast<float>(100 - unit->getTurnCount()) / static_cast<float>(spd);
        if (ticksNeeded < minTicksNeeded) {
            minTicksNeeded = ticksNeeded;
            nextUnit = unit;
        }
    }

    if (!nextUnit) {
        std::cout << "Semua unit mati?? Battle harusnya selesai!" << std::endl;
        battleOver = true;
        return;
    }

    // Advance each unit's turn count
    for (auto* unit : units) {
        if (unit->isDead()) continue;
        int spd = unit->getEffectiveStats().getSPD();
        unit->advanceTurnCount(spd * minTicksNeeded);
    }

    // Set current unit to the next unit
    currentUnit = nextUnit;

    std::cout << "Sekarang giliran " << currentUnit->getName() << "!" << std::endl;
}

