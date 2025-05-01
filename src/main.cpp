#include <iostream>
#include "unit/character/Fighter.hpp"
#include "unit/character/Assassin.hpp"
#include "unit/character/Mage.hpp"
#include "unit/character/Berserker.hpp"
#include "unit/character/Necromancer.hpp"
#include "unit/mob/Mob.hpp"
#include "unit/mob/SkeletonMob.hpp"
#include "unit/mob/UndeadMob.hpp"
#include "unit/mob/GhoulMob.hpp"
#include "unit/mob/SpiritMob.hpp"
#include "unit/mob/SergioMob.hpp"
#include "unit/mob/BlastwickMob.hpp"
#include "battle/BattleManager.hpp"
#include "battle/CLIObserver.hpp"
#include "effect/Effect.hpp"
#include "effect/LastingEffect.hpp"


int main()
{
    // // Instantiate characters
    // // Fighter     fighter("Fighter");
    Assassin    assassin("syafiq", 75, 10, 10, nullptr, nullptr);
    // // Mage        mage("Mage");
    // // Berserker   berserker("Berserker");
    // // Necromancer necro("Necromancer");

    // Instantiate a mob
    SkeletonMob skeleton("riza", 1, 1);
    UndeadMob undead("kinan", 1, 1);
    GhoulMob ghoul("bernadya", 1, 1);
    SpiritMob spirit("farhan", 1, 1);
    SergioMob sergio("jokowi", 75, 200);
    BlastwickMob blastwick("prabowo", 5, 200);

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
    std::vector<Unit*> enemies = {&blastwick};
    BattleManager battleManager(players, enemies);
    
    CLIObserver cli;
    battleManager.addObserver(&cli);
    battleManager.startBattle();
    return 0;
}