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
#include "unit/mob/DeathMob.hpp"
#include "unit/mob/FlibbertigibbetMob.hpp"
#include "unit/mob/Minion.hpp"
#include "battle/BattleManager.hpp"
#include "battle/CLIObserver.hpp"
#include "effect/Effect.hpp"
#include "effect/LastingEffect.hpp"

#include "effect/lasting/DaybreakEffect.hpp"
#include "effect/lasting/NightfallEffect.hpp"

#include "item/ItemDatabase.hpp"
#include "shop/Shop.hpp"
#include "inventory/Inventory.hpp"

int main()
{
    // // Instantiate characters
    // // Fighter     fighter("Fighter");
    Assassin    assassin("syafiq", 75, 10, 10, nullptr, nullptr);
    SkillTree sikil("Assassin", 100);
    sikil.UnlockSkill("1");
    sikil.UnlockSkill("1.1");
    sikil.UnlockSkill("2");
    sikil.UnlockSkill("3");
    sikil.UnlockSkill("5");
    Assassin    assassin("syafiq", 100, 10, 10, &sikil);
    // // Mage        mage("Mage");
    // // Berserker   berserker("Berserker");
    // // Necromancer necro("Necromancer");

    // Instantiate a mob
    SkeletonMob skeleton("riza", 1, 0);
    UndeadMob undead("kinan", 1, 0);
    GhoulMob ghoul("bernadya", 1, 0);
    SpiritMob spirit("farhan", 1, 0);
    SergioMob sergio("jokowi", 75, 0);
    BlastwickMob blastwick("prabowo", 5, 0);
    DeathMob death("sisop", 75, 0);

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
    std::vector<Unit*> enemies = {&death};
    BattleManager battleManager(players, enemies);
    
    CLIObserver cli;
    battleManager.addObserver(&cli);
    battleManager.startBattle();
    SergioMob sergio("jokowi", 100, 0);
    BlastwickMob blastwick("prabowo", 100, 0);
    DeathMob death("sisop", 100, 0);
    FlibbertigibbetMob filbert("dunkin", 100, 0);
    Minion minion(&sergio, 3);


    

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
    blastwick.setBattleManager(&battleManager);
    filbert.setBattleManager(&battleManager);
    DaybreakEffect().apply(&blastwick, &blastwick);
    battleManager.startBattle();

    return 0;
}