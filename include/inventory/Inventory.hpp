#ifndef INVENTORY_HPP
#define INVENTORY_HPP

#include <vector>
#include <string>
#include "item/Item.hpp"
#include "item/ItemDatabase.hpp"
#include <map>
#include <fstream> // Untuk file handling

class Inventory
{
private:
    /*Backpack dibikin static biar shared antar 2 karakter*/
    static std::vector<std::vector<Item *>> backpackSlots;    // 2D vector for backpack slots
    std::vector<std::vector<int>> backpackStackCounts; // 2D vector for stack counts
    /*Equipment tetep unik per karakter*/
    std::map<std::string, Item *> equippedItems;       // Map for equipped items
    static const std::vector<std::string> EQUIP_SLOTS;

public:
    static const int ROWS = 8; // Row Max
    static const int COLS = 4; // Column Max

    // ctor
    Inventory();

    // Add and Remove Items
    bool addItemToBackpack(Item *item, int count = 1);
    bool removeItemFromBackpack(Item *item, int count = 1);

    // Equip and Unequip Items
    bool equipItem(const std::string &slot, Item *item);
    bool unequipItem(const std::string &slot);
    bool isItemEquipped(Item* item) const;

    // Print Inventory
    void printInventory() const;

    // Check if Inventory is Full
    bool isFull() const;

    // Save/Load
    void saveBackpack(std::ofstream &outFile) const;
    void loadBackpack(std::ifstream &inFile, ItemDatabase &db);
    void saveEquipment(std::ofstream &outFile) const;
    void loadEquipment(std::ifstream &inFile, ItemDatabase &db);

    Item *getBackpackSlot(int row, int col) const
    {
        return backpackSlots[row][col];
    }
    int getBackpackCount(int row, int col) const
    {
        return backpackStackCounts[row][col];
    }

    // read‐only access to equipped items by slot name
    Item *getEquipped(const std::string &slot) const
    {
        auto it = equippedItems.find(slot);
        return (it != equippedItems.end()) ? it->second : nullptr;
    }
};

#endif // INVENTORY_HPP