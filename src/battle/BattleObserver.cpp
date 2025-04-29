#include "battle/BattleObserver.hpp"
#include "unit/Unit.hpp"
#include <iostream>

class CLIObserver : public BattleObserver {
public:
    void onSkillUsed(const std::string& skillName, Unit* user, Unit* target) override {
        std::cout << user->getName() << " used " << skillName << " on " << target->getName() << "!" << std::endl;
    }

    void onDamageDealt(int damage, Unit* target) override {
        std::cout << target->getName() << " took " << damage << " damage!" << std::endl;
    }

    void onTurnStart(Unit* currentTurnCharacter) override {
        std::cout << "== Turn Start: " << currentTurnCharacter->getName() << " ==" << std::endl;
    }

    void onTurnEnd(Unit* currentTurnCharacter) override {
        std::cout << "== Turn End: " << currentTurnCharacter->getName() << " ==" << std::endl;
    }

    void onBattleEnded(bool won) override {
        if (won) {
            std::cout << "Battle ended: You Win!" << std::endl;
        } else {
            std::cout << "Battle ended: You Lose..." << std::endl;
        }
    }

    void onUnitDead(Unit* unit) override {
        std::cout << unit->getName() << " has fallen!" << std::endl;
    }
};
