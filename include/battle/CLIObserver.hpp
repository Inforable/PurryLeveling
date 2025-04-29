#pragma once

#include "battle/BattleObserver.hpp"
#include <iostream>

class CLIObserver : public BattleObserver {
public:
    void onSkillUsed(const std::string& skillName, Unit* user, Unit* target);

    void onDamageDealt(int damage, Unit* target);

    void onTurnStart(Unit* currentTurnCharacter);

    void onTurnEnd(Unit* currentTurnCharacter) override;

    void onBattleEnded(bool won) override;

    void onUnitDead(Unit* unit) override;
};
