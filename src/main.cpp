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
#include "battle/BattleManager.hpp"
#include "battle/CLIObserver.hpp"
#include "effect/Effect.hpp"
#include "effect/LastingEffect.hpp"

#include "item/ItemDatabase.hpp"
#include "shop/Shop.hpp"
#include "inventory/Inventory.hpp"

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
    std::vector<Unit*> enemies = {&skeleton, &sergio};
    BattleManager battleManager(players, enemies);
    
    CLIObserver cli;
    battleManager.addObserver(&cli);
    battleManager.startBattle();    
    // ITEM
    std::string configPath = "/home/wiweka/if2010-2425-tubes-1-zzz/config";
    ItemDatabase db;
    db.loadItem("config/item.txt");
    db.printItem();
    cout << endl;

    Shop s;
    s.loadShop("config/shop.txt");
    s.printShop();
    cout << endl;

    db.clear();
    s.clear();
  
    // load shop
    Shop sh;
    sh.loadShop("config/shop.txt"); 
    sh.printShop();
    // load inventory
    Inventory inventory;
    ifstream inFile("config/backpack.txt");
    inventory.loadBackpack(inFile);
    ifstream inFileEquip("config/equipment.txt");
    inventory.loadEquipment(inFileEquip);
    cout << "\n=== Loaded Inventory ===\n";
    inventory.printInventory();
    // add item to backpack
    Item* item1 = ItemDatabase::getItem("EXC");
    inventory.addItemToBackpack(item1, 10);
    Item* item2 = ItemDatabase::getItem("DRA");
    inventory.addItemToBackpack(item2, 5);
    // save inventory
    ofstream invFile("config/backpack.txt");
    inventory.saveBackpack(invFile);
    invFile.close();
    ofstream equipFile("config/equipment.txt");
    inventory.saveEquipment(equipFile);
    equipFile.close();
    inventory.printInventory();

    return 0;
}