#include "battle/BattleObserver.hpp"
#include "battle/CLIObserver.hpp"
#include "unit/Unit.hpp"
#include <iostream>

void CLIObserver::onSkillUsed(const std::string& skillName, Unit* user, Unit* target) {
    std::cout << user->getName() << " used " << skillName << " on " << target->getName() << "!" << std::endl;
}

void CLIObserver::onDamageDealt(int damage, Unit* target) {
    if (damage == 0) {
        std::cout << target->getName() << " dodged an attack!" << std::endl;
    }
    else {
        std::cout << target->getName() << " took " << damage << " damage!" << std::endl;
    }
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
    const auto& effects = currentTurnCharacter->getActiveEffects();
    for (const auto& [effectName, effectPtr] : effects) {
        std::cout << "- " << effectPtr->getName()
                    << " (" << effectPtr->getRemainingDuration() << ")"
                    << std::endl;
    }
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

void CLIObserver::onEffectActivated(Unit* host, std::shared_ptr<Effect> effect) {
    std::cout << host->getName() << "'s effect activated: " << effect->getName() << std::endl;
}

void CLIObserver::onEffectApplied(Unit* host, std::shared_ptr<Effect> effect) {
    std::cout << host->getName() << " is affected by: " << effect->getName() << std::endl;
}

void CLIObserver::onBasicAttack(Unit* attacker, Unit* target) {
    std::cout << attacker->getName() << " attacks " << target->getName() << " with a basic attack!" << std::endl;
}

void CLIObserver::onMissedAttack(Unit* attacker, Unit* target) {
    std::cout << attacker->getName() << "'s attack missed " << target->getName() << "!" << std::endl;
}

void CLIObserver::onCriticalHit(Unit* attacker, Unit* target, int damage) {
    std::cout << "Critical hit! " << attacker->getName() << " dealt " << damage
              << " to " << target->getName() << "!" << std::endl;
}

void CLIObserver::onHeal(Unit* target, int amount) {
    std::cout << target->getName() << " healed for " << amount << " HP." << std::endl;
}

void CLIObserver::onEffectExpired(Unit* host, std::shared_ptr<Effect> effect) {
    std::cout << host->getName() << "'s effect expired: " << effect->getName() << std::endl;
}

void CLIObserver::onEffectResisted(Unit* target, std::shared_ptr<Effect> effect) {
    std::cout << target->getName() << " resisted the effect: " << effect->getName() << std::endl;
}

void CLIObserver::onManaChange(Unit* unit, int delta) {
    if (delta < 0)
        std::cout << unit->getName() << " lost " << -delta << " MP." << std::endl;
    else
        std::cout << unit->getName() << " restored " << delta << " MP." << std::endl;
}

void CLIObserver::onHPChange(Unit* unit, int delta) {
    if (delta < 0)
        std::cout << unit->getName() << " lost " << -delta << " HP." << std::endl;
    else
        std::cout << unit->getName() << " recovered " << delta << " HP." << std::endl;
}

void CLIObserver::onSummon(Unit* summoner, Unit* summon) {
    std::cout << summoner->getName() << " summoned " << summon->getName() << "!" << std::endl;
}

void CLIObserver::onUnitRevived(Unit* unit) {
    std::cout << unit->getName() << " has been revived!" << std::endl;
}

void CLIObserver::onLogEvent(const std::string& message) {
    std::cout << "[Log] " << message << std::endl;
}
