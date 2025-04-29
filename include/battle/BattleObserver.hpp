#ifndef BATTLE_OBSERVER_HPP
#define BATTLE_OBSERVER_HPP
#include <string>

class Unit; // Forward declaration

class BattleObserver {
public:
    virtual void onSkillUsed(const std::string& skillName, Unit* user, Unit* target) = 0;
    virtual void onDamageDealt(int damage, Unit* target) = 0;
    virtual void onTurnStart(Unit* currentTurnCharacter) = 0;
    virtual void onTurnEnd(Unit* currentTurnCharacter) = 0;
    virtual void onBattleEnded(bool won) = 0;
    virtual void onUnitDead(Unit* unit) = 0;
    virtual ~BattleObserver() = default;
};

#endif
