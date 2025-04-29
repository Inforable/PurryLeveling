#include <iostream>
#include "character/Fighter.hpp"
#include "character/Assassin.hpp"
#include "character/Mage.hpp"
#include "character/Berserker.hpp"
#include "character/Necromancer.hpp"
#include "mob/Mob.hpp"
#include "item/ItemDatabase.hpp"
#include "shop/Shop.hpp"
#include "inventory/Inventory.hpp"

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