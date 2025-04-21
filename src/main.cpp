#include <iostream>
#include "character/Fighter.hpp"
#include "character/Assassin.hpp"
#include "character/Mage.hpp"
#include "character/Berserker.hpp"
#include "character/Necromancer.hpp"
#include "mob/Mob.hpp"

int main()
{
    // Instantiate characters
    Fighter     fighter("Fighter");
    Assassin    assassin("Assassin");
    Mage        mage("Mage");
    Berserker   berserker("Berserker");
    Necromancer necro("Necromancer");

    // Instantiate a mob
    Mob skeleton("Skeleton", 1, 50);

    // Verify Character status
    std::cout << "\n-- Character Statuses --\n";
    fighter.printStatus();
    assassin.printStatus();
    mage.printStatus();
    berserker.printStatus();
    necro.printStatus();

    // Verify Mob
    std::cout << "\n-- Mob Info --\n";
    std::cout << "Name       : " << skeleton.getName() << "\n";
    std::cout << "Level      : " << skeleton.getLevel() << "\n";
    std::cout << "EXP Reward : " << skeleton.getExpReward() << "\n";

    return 0;
}