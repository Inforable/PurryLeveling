#include "../../include/inventory/Inventory.hpp"
#include <iostream>
#include <iomanip>

Inventory::Inventory() {
    backpackSlots.resize(ROWS, vector<Item*>(COLS, nullptr));  // Initialize empty slots
    backpackStackCounts.resize(ROWS, vector<int>(COLS, 0));  // Initialize stack counts to 0
}

bool Inventory::addItemToBackpack(Item* item, int count) {
    for (int row = 0; row < ROWS; ++row) {
        for (int col = 0; col < COLS; ++col) {
            if (backpackSlots[row][col] == nullptr) {
                backpackSlots[row][col] = item;
                backpackStackCounts[row][col] = count;
                return true;
            } else if (backpackSlots[row][col]->getId() == item->getId() && backpackStackCounts[row][col] < 64) {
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

bool Inventory::removeItemFromBackpack(Item* item, int count) {
    for (int row = 0; row < ROWS; ++row) {
        for (int col = 0; col < COLS; ++col) {
            if (backpackSlots[row][col] == item) {
                if (backpackStackCounts[row][col] >= count) {
                    backpackStackCounts[row][col] -= count;
                    if (backpackStackCounts[row][col] == 0) {
                        backpackSlots[row][col] = nullptr; // Delete slot if empty
                    }
                    return true;
                }
            }
        }
    }
    return false;
}

bool Inventory::equipItem(const string& slot, Item* item) {
    if (item == nullptr) return false;
    equippedItems[slot] = item;
    return true;
}

bool Inventory::unequipItem(const string& slot) {
    auto it = equippedItems.find(slot);
    if (it != equippedItems.end()) {
        equippedItems.erase(it);
        return true;
    }
    return false;
}

void Inventory::printInventory() const {
    cout << "===== Backpack =====\n";
    for (int row = 0; row < ROWS; ++row) {
        for (int col = 0; col < COLS; ++col) {
            if (backpackSlots[row][col]) {
                cout << setw(10) << backpackSlots[row][col]->getName() 
                          << " x" << setw(3) << backpackStackCounts[row][col] << " | ";
            } else {
                cout << setw(10) << "[Empty]"  << " |";
            }
        }
        cout << endl;
    }

    cout << "\n===== Equipped Items =====\n";
    for (const auto& equipped : equippedItems) {
        cout << equipped.first << ": " << equipped.second->getName() << endl;
    }
}

bool Inventory::isFull() const {
    for (int row = 0; row < ROWS; ++row) {
        for (int col = 0; col < COLS; ++col) {
            if (backpackSlots[row][col] == nullptr) {
                return false;
            }
        }
    }
    return true;
}

void Inventory::saveBackpack(ofstream& outFile) const {
    for (int row = 0; row < ROWS; ++row) {
        for (int col = 0; col < COLS; ++col) {
            if (backpackSlots[row][col]) {
                outFile << row << " " << col << " " << backpackSlots[row][col]->getId() 
                        << " " << backpackStackCounts[row][col] << "\n";
            }
        }
    }
}

void Inventory::loadBackpack(ifstream& inFile) {
    string itemID;
    int row, col, stackCount;
    while (inFile >> row >> col >> itemID >> stackCount) {
        Item* item = ItemDatabase::getItem(itemID);
        if (item) {
            addItemToBackpack(item, stackCount);
        }
    }
}

void Inventory::saveEquipment(ofstream& outFile) const {
    for (const auto& equipped : equippedItems) {
        outFile << equipped.first << " " << equipped.second->getId() << "\n";
    }
}

void Inventory::loadEquipment(ifstream& inFile) {
    string slot, itemID;
    while (inFile >> slot >> itemID) {
        Item* item = ItemDatabase::getItem(itemID);
        if (item) {
            equipItem(slot, item);
        }
    }
}
