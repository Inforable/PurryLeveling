#ifndef INVENTORY_HPP
#define INVENTORY_HPP

#include <vector>
#include <string>
#include "../item/Item.hpp"
#include "../item/ItemDatabase.hpp"
#include <map>
#include <fstream>  // Untuk file handling

class Inventory {
private:
    static const int ROWS = 8; // Row Max
    static const int COLS = 4; // Column Max
    vector<vector<Item*>> backpackSlots; // 2D vector for backpack slots
    vector<vector<int>> backpackStackCounts; // 2D vector for stack counts
    map<string, Item*> equippedItems; // Map for equipped items

public:
    // ctor
    Inventory();

    // Add and Remove Items
    bool addItemToBackpack(Item* item, int count = 1);
    bool removeItemFromBackpack(Item* item, int count = 1);

    // Equip and Unequip Items
    bool equipItem(const string& slot, Item* item);
    bool unequipItem(const string& slot);

    // Print Inventory
    void printInventory() const;

    // Check if Inventory is Full
    bool isFull() const;

    // Save/Load
    void saveBackpack(ofstream& outFile) const;
    void loadBackpack(ifstream& inFile);
    void saveEquipment(ofstream& outFile) const;
    void loadEquipment(ifstream& inFile);
};

#endif // INVENTORY_HPP