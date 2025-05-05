#include "inventory/Inventory.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>

using namespace std;

const std::vector<std::string> Inventory::EQUIP_SLOTS = {
    "WEAPON",
    "ARMOR_HEAD",
    "ARMOR_BODY",
    "ARMOR_FOOT",
    "PENDANT"};

std::vector<std::vector<Item*>> Inventory::backpackSlots(ROWS, std::vector<Item*>(COLS, nullptr));

Inventory::Inventory()
{
    backpackSlots.resize(ROWS, vector<Item *>(COLS, nullptr)); // Initialize empty slots
    backpackStackCounts.resize(ROWS, vector<int>(COLS, 0));    // Initialize stack counts to 0
}

Item *Inventory::getBackpackSlot(int row, int col) const
{
    return backpackSlots[row][col];
}
int Inventory::getBackpackCount(int row, int col) const
{
    return backpackStackCounts[row][col];
}

// read‐only access to equipped items by slot name
Item *Inventory::getEquipped(const std::string &slot) const
{
    auto it = equippedItems.find(slot);
    return (it != equippedItems.end()) ? it->second : nullptr;
}

bool Inventory::addItemToBackpack(Item *item, int count)
{
    for (int row = 0; row < ROWS; ++row)
    {
        for (int col = 0; col < COLS; ++col)
        {
            if (backpackSlots[row][col] == nullptr)
            {
                backpackSlots[row][col] = item;
                backpackStackCounts[row][col] = count;
                return true;
            }
            else if (backpackSlots[row][col]->getId() == item->getId() && backpackStackCounts[row][col] < 64)
            {
                int currentStack = backpackStackCounts[row][col];
                int maxStack = 64;
                int addable = min(maxStack - currentStack, count);
                backpackStackCounts[row][col] += addable;
                return true;
            }
        }
    }
    return false;
}

bool Inventory::removeItemFromBackpack(Item *item, int count)
{
    for (int row = 0; row < ROWS; ++row)
    {
        for (int col = 0; col < COLS; ++col)
        {
            if (backpackSlots[row][col] == item)
            {
                if (backpackStackCounts[row][col] >= count)
                {
                    backpackStackCounts[row][col] -= count;
                    if (backpackStackCounts[row][col] == 0)
                    {
                        backpackSlots[row][col] = nullptr; // Delete slot if empty
                    }
                    return true;
                }
            }
        }
    }
    return false;
}

bool Inventory::equipItem(const std::string &slot, Item *item)
{
    if (item == nullptr)
        return false;

    // Remember whatever was in that slot
    Item *oldItem = nullptr;
    auto it = equippedItems.find(slot);
    if (it != equippedItems.end())
    {
        oldItem = it->second;
        addItemToBackpack(oldItem, 1);
    }

    // Equip the new one
    equippedItems[slot] = item;
    removeItemFromBackpack(item, 1);

    // Return the displaced item (or nullptr)
    return true;
}

bool Inventory::unequipItem(const string &slot)
{
    auto it = equippedItems.find(slot);
    if (it != equippedItems.end())
    {
        Item *item = it->second;
        equippedItems.erase(it);
        addItemToBackpack(item, 1);
        return true;
    }
    return false;
}

bool Inventory::isItemEquipped(Item* item) const {
    for (const auto& [slot, eq] : equippedItems) {
        if (eq == item) return true;
    }
    return false;
}

void Inventory::printInventory() const
{
    cout << "===== Backpack =====\n";
    for (int row = 0; row < ROWS; ++row)
    {
        for (int col = 0; col < COLS; ++col)
        {
            if (backpackSlots[row][col])
            {
                cout << setw(10) << backpackSlots[row][col]->getName()
                     << " x" << setw(3) << backpackStackCounts[row][col] << " | ";
            }
            else
            {
                cout << setw(10) << "[Empty]" << " |";
            }
        }
        cout << endl;
    }

    cout << "\n===== Equipped Items =====\n";
    for (const auto &equipped : equippedItems)
    {
        cout << equipped.first << ": " << equipped.second->getName() << endl;
    }
}

bool Inventory::isFull() const
{
    for (int row = 0; row < ROWS; ++row)
    {
        for (int col = 0; col < COLS; ++col)
        {
            if (backpackSlots[row][col] == nullptr)
            {
                return false;
            }
        }
    }
    return true;
}

void Inventory::saveBackpack(std::ofstream &outFile) const
{
    for (int row = 0; row < ROWS; ++row)
    {
        for (int col = 0; col < COLS; ++col)
        {
            if (backpackSlots[row][col])
            {
                outFile << row << " " << col << " " << backpackSlots[row][col]->getId()
                        << " " << backpackStackCounts[row][col] << "\n";
            }
        }
    }
}

void Inventory::loadBackpack(std::ifstream &inFile, ItemDatabase &db)
{
    string itemID;
    int row, col, stackCount;
    while (inFile >> row >> col >> itemID >> stackCount)
    {
        Item *item = db.getItem(itemID);
        if (!item) {
            std::cerr << "[WARNING] Item ID not found: " << itemID << std::endl;
            continue;
        }

        backpackSlots[row][col] = item;
        backpackStackCounts[row][col] = stackCount;
    }
}

void Inventory::saveEquipment(std::ofstream &outFile) const
{
    // one slot per line, always print the slot name first
    for (auto &slot : EQUIP_SLOTS)
    {
        outFile << slot;
        auto it = equippedItems.find(slot);
        if (it != equippedItems.end())
        {
            outFile << ' ' << it->second->getId();
        }
        outFile << '\n';
    }
}

void Inventory::loadEquipment(std::ifstream &inFile, ItemDatabase &db)
{
    equippedItems.clear();
    std::string line;
    while (std::getline(inFile, line))
    {
        if (line.empty())
            continue;
        std::istringstream iss(line);
        std::string slot, id;
        iss >> slot;
        // if there's a second token, it's the 3-letter ID
        if (iss >> id)
        {
            if (auto *item = db.getItem(id))
            {
                equipItem(slot, item);
            }
        }
    }
}