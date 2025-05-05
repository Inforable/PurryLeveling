#include "battle/BattleManager.hpp"
#include "unit/Unit.hpp"
#include <iostream>

BattleManager::BattleManager(std::vector<Unit *> playerUnits, std::vector<Unit *> mobUnits)
    : playerUnits(playerUnits), mobUnits(mobUnits)
{
    units.insert(units.end(), playerUnits.begin(), playerUnits.end());
    units.insert(units.end(), mobUnits.begin(), mobUnits.end());
}
void BattleManager::addObserver(BattleObserver *observer)
{
    observers.push_back(observer);
}

void BattleManager::removeObserver(BattleObserver *observer)
{
    observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
}

void BattleManager::notifySkillUsed(const std::string &skillName, Unit *user, Unit *target)
{
    for (BattleObserver *observer : observers)
    {
        observer->onSkillUsed(skillName, user, target);
    }
}

void BattleManager::notifyDamageDealt(int damage, Unit *target)
{
    for (BattleObserver *observer : observers)
    {
        observer->onDamageDealt(damage, target);
    }
}

void BattleManager::notifyTurnStart(Unit *currentTurnCharacter)
{
    for (BattleObserver *observer : observers)
    {
        observer->onTurnStart(currentTurnCharacter);
    }
}

void BattleManager::notifyTurnEnd(Unit *currentTurnCharacter)
{
    for (BattleObserver *observer : observers)
    {
        observer->onTurnEnd(currentTurnCharacter);
    }
}

void BattleManager::notifyBattleEnded(bool won)
{
    for (BattleObserver *observer : observers)
    {
        observer->onBattleEnded(won);
    }
}

void BattleManager::notifyUnitDead(Unit *unit)
{
    for (BattleObserver *observer : observers)
    {
        observer->onUnitDead(unit);
    }
}

void BattleManager::notifyEffectActivated(Unit *host, std::shared_ptr<Effect> effect)
{
    for (BattleObserver *observer : observers)
    {
        observer->onEffectActivated(host, effect);
    }
}

void BattleManager::notifyEffectApplied(Unit *host, std::shared_ptr<Effect> effect)
{
    for (BattleObserver *observer : observers)
    {
        observer->onEffectApplied(host, effect);
    }
}

void BattleManager::notifyBasicAttack(Unit *attacker, Unit *target)
{
    for (BattleObserver *observer : observers)
    {
        observer->onBasicAttack(attacker, target);
    }
}

void BattleManager::notifyMissedAttack(Unit *attacker, Unit *target)
{
    for (BattleObserver *observer : observers)
    {
        observer->onMissedAttack(attacker, target);
    }
}

void BattleManager::notifyCriticalHit(Unit *attacker, Unit *target, int damage)
{
    for (BattleObserver *observer : observers)
    {
        observer->onCriticalHit(attacker, target, damage);
    }
}

void BattleManager::notifyHeal(Unit *target, int amount)
{
    for (BattleObserver *observer : observers)
    {
        observer->onHeal(target, amount);
    }
}

void BattleManager::notifyEffectExpired(Unit *host, std::shared_ptr<Effect> effect)
{
    for (BattleObserver *observer : observers)
    {
        observer->onEffectExpired(host, effect);
    }
}

void BattleManager::notifyEffectResisted(Unit *target, std::shared_ptr<Effect> effect)
{
    for (BattleObserver *observer : observers)
    {
        observer->onEffectResisted(target, effect);
    }
}

void BattleManager::notifyManaChange(Unit *unit, int delta)
{
    for (BattleObserver *observer : observers)
    {
        observer->onManaChange(unit, delta);
    }
}

void BattleManager::notifyHPChange(Unit *unit, int delta)
{
    for (BattleObserver *observer : observers)
    {
        observer->onHPChange(unit, delta);
    }
}

void BattleManager::notifySummon(Unit *summoner, Unit *summon)
{
    for (BattleObserver *observer : observers)
    {
        observer->onSummon(summoner, summon);
    }
}

void BattleManager::notifyUnitRevived(Unit *unit)
{
    for (BattleObserver *observer : observers)
    {
        observer->onUnitRevived(unit);
    }
}

bool BattleManager::startBattle()
{
    bool won;
    for (auto unit : units)
    {
        unit->setBattleManager(this);
    }
    while (!battleOver)
    {
        // Advance next turn
        nextTurn(); // Advance the turn for the current unit
        if (currentUnit)
        {
            if (currentUnit->onTurnStart())
            {
                notifyTurnStart(currentUnit);
            }
            currentUnit->onTurnEnd();
        }
        // Check if the battle is over
        if (isBattleOver())
        {
            won = checkBattleOutcome(); // Check if the battle is over and determine the outcome
            notifyBattleEnded(won);          // Notify observers about the battle outcome
            break;                           // Exit the loop if the battle is over
        }
    }
    return won;
}

bool BattleManager::isBattleOver()
{
    // Check if all units on the player's side are dead
    bool allPlayerDead = std::all_of(playerUnits.begin(), playerUnits.end(), [](Unit *unit)
                                     { return unit->isDead(); });

    // Check if all units on the enemy's side are dead
    bool allEnemyDead = std::all_of(mobUnits.begin(), mobUnits.end(), [](Unit *unit)
                                    { return unit->isDead(); });

    if (allPlayerDead || allEnemyDead)
    {
        battleOver = true; // Battle is over
        return true;
    }

    return false;
}

bool BattleManager::checkBattleOutcome()
{
    // Check if all units on the player's side are dead
    bool allMobDead = std::all_of(mobUnits.begin(), mobUnits.end(), [](Unit *unit)
                                  { return unit->isDead(); });
    return allMobDead;
}

void BattleManager::addUnit(Unit *character, bool isPlayerUnit)
{
    units.push_back(character);
    if (isPlayerUnit)
    {
        playerUnits.push_back(character);
    }
    else
    {
        mobUnits.push_back(character);
    }
}

void BattleManager::nextTurn()
{
    // std::cout << "masuk1" << std::endl;
    // Reset the turn count for current unit to 0
    if (currentUnit)
        currentUnit->resetTurnCount();
    // std::cout << "masuk2" << std::endl;

    // Calculate ticks needed
    Unit *nextUnit = nullptr;
    float minTicksNeeded = 9999999.f;
    for (auto *unit : units)
    {
        // std::cout << "masuk3" << std::endl;
        if (unit->isDead())
            continue;
        // std::cout << "masuk4" << std::endl;
        int spd = unit->getEffectiveStats().getSPD();
        // std::cout << "masuk5 " << spd << std::endl;
        float ticksNeeded = static_cast<float>(100 - unit->getTurnCount()) / static_cast<float>(spd);
        if (ticksNeeded < minTicksNeeded)
        {
            minTicksNeeded = ticksNeeded;
            nextUnit = unit;
        }
    }

    if (!nextUnit)
    {
        battleOver = true;
        return;
    }
    // std::cout << "masuk6" << std::endl;
    // Advance each unit's turn count
    for (auto *unit : units)
    {
        // std::cout << "masuk9" << std::endl;
        if (unit->isDead())
            continue;
        // std::cout << "masuk10" << std::endl;
        int spd = unit->getEffectiveStats().getSPD();
        // // std::cout << "masuk11 " << spd << std::endl;
        // // std::cout << unit->getName() << std::endl;
        // // if (!unit) std::cout << "hilang";
        // // std::cout << "masuk11 " << minTicksNeeded << std::endl;
        // // std::cout << "Stats for unit: " << unit->getName() << std::endl;
        // // std::cout << "Before getSPD()" << std::endl;
        // // std::cout << unit->getEffectiveStats().getSPD() << std::endl;
        // std::cout << "After getSPD()" << std::endl;

        // std::cout << "Before getTurnCount()" << std::endl;
        // std::cout << unit->getTurnCount() << std::endl;
        // std::cout << "After getTurnCount()" << std::endl;

        unit->advanceTurnCount(spd * minTicksNeeded);
        // std::cout << "masuk8" << std::endl;
    }
    // std::cout << "masuk7" << std::endl;

    // Set current unit to the next unit
    currentUnit = nextUnit;
}
