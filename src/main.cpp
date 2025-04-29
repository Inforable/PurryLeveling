#include <iostream>
#include "unit/character/Fighter.hpp"
#include "unit/character/Assassin.hpp"
#include "unit/character/Mage.hpp"
#include "unit/character/Berserker.hpp"
#include "unit/character/Necromancer.hpp"
#include "unit/mob/Mob.hpp"
#include "unit/mob/SkeletonMob.hpp"
#include "battle/BattleManager.hpp"
#include "battle/CLIObserver.hpp"
#include "effect/Effect.hpp"
#include "effect/LastingEffect.hpp"


int main()
{
    std::cout <<"HALO" << std::endl;
    // // Instantiate characters
    // // Fighter     fighter("Fighter");
    Assassin    assassin("Assassin", 75, 10, 10, nullptr, nullptr);
    // // Mage        mage("Mage");
    // // Berserker   berserker("Berserker");
    // // Necromancer necro("Necromancer");

    // Instantiate a mob
    SkeletonMob skeleton("MAMA", 1, 1);
    SkeletonMob skeleton2("PAPA", 1, 1);

    // // Verify Character status
    // // std::cout << "\n-- Character Statuses --\n";
    // // fighter.printStatus();
    // // assassin.printStatus();
    // // mage.printStatus();
    // // berserker.printStatus();
    // // necro.printStatus();

    // // Verify Mob
    // std::cout << "\n-- Mob Info --\n";
    // std::cout << "Name       : " << skeleton.getName() << "\n";
    // std::cout << "Level      : " << skeleton.getLevel() << "\n";
    // std::cout << "EXP Reward : " << skeleton.getExpReward() << "\n";
    
    std::vector<Unit*> players = {&assassin};
    std::vector<Unit*> enemies = {&skeleton, &skeleton2};
    BattleManager battleManager(players, enemies);
    
    CLIObserver cli;
    battleManager.addObserver(&cli);
    battleManager.startBattle();
    return 0;
}