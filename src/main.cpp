#include <iostream>
#include "../include/item/ItemDatabase.hpp"
#include "../include/shop/Shop.hpp"
#include "../include/inventory/Inventory.hpp"
#include "../include/mob/MobLootManager.hpp"

int main() {
    // load item
    ItemDatabase db;
    db.loadItem("config/item.txt");
    db.printItem();
    cout << endl;
    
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
    cout << endl;

    // load MobLoot
    MobLootManager ml;
    ml.loadMobLoots("config/mobloot.txt");
    ml.printMobLoot();
}