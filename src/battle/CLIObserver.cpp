#include "battle/BattleObserver.hpp"
#include "battle/CLIObserver.hpp"
#include "unit/Unit.hpp"
#include <iostream>

void CLIObserver::onSkillUsed(const std::string& skillName, Unit* user, Unit* target) {
    std::cout << user->getName() << " used " << skillName << " on " << target->getName() << "!" << std::endl;
}

void CLIObserver::onDamageDealt(int damage, Unit* target) {
    std::cout << target->getName() << " took " << damage << " damage!" << std::endl;
    std::cout << target->getCurrentHP() << " left!" << std::endl;
}

void CLIObserver::onTurnStart(Unit* unit) {
    std::cout << "== Turn Start: " << unit->getName() << " ==" << std::endl;
    std::cout << "Current HP: " << unit->getCurrentHP() << " HP" << std::endl;
    if (unit->getTag() != Tag::ENEMY) {
        // Player's unit → prompt input
        std::cout << "[1] Attack\n[2] Skill\n[3] Pass\n> ";
        int choice;
        std::cin >> choice;
        if (choice == 1) {
            std::vector<Unit*> targets = unit->getMobUnits();
            std::cout << "== Select Target: " << std::endl;
            int i;
            for (i = 0; i < targets.size(); i++) {
                std::cout << "[" << i+1 << "] " << targets.at(i)->getName() << std::endl;
            }
            std::cin >> choice;
            unit->attack(targets.at(choice-1));
        }
        if (choice == 2) {
            std::cout << "== Select Skill: " << std::endl;
            int size = unit->getSkills().size();
            int i;
            for (i = 0; i < size; i++) {
                std::cout << "[" << i+1 << "] " << unit->getSkills().at(i)->getName() << std::endl;
            }
        }
        // handle input: call battleManager->playerAction(choice, unit);
    }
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
    std::cout << unit->getName() << " is dead!" << std::endl;
}
