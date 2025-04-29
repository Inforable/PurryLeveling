#include "battle/BattleObserver.hpp"
#include "battle/CLIObserver.hpp"
#include "unit/Unit.hpp"
#include <iostream>

void CLIObserver::onSkillUsed(const std::string& skillName, Unit* user, Unit* target) {
    std::cout << user->getName() << " used " << skillName << " on " << target->getName() << "!" << std::endl;
}

void CLIObserver::onDamageDealt(int damage, Unit* target) {
    std::cout << target->getName() << " took " << damage << " damage!" << std::endl;
}

void CLIObserver::onTurnStart(Unit* currentTurnCharacter) {
    std::cout << "== Turn Start: " << currentTurnCharacter->getName() << " ==" << std::endl;
}

void CLIObserver::onTurnEnd(Unit* currentTurnCharacter) {
    std::cout << "== Turn End: " << currentTurnCharacter->getName() << " ==" << std::endl;
}

void CLIObserver::onBattleEnded(bool won) {
    if (won) {
        std::cout << "Battle ended: You Win!" << std::endl;
    } else {
        std::cout << "Battle ended: You Lose..." << std::endl;
    }
}

void CLIObserver::onUnitDead(Unit* unit) {
    std::cout << unit->getName() << " has fallen!" << std::endl;
}
