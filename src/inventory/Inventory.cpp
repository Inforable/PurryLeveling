#include "inventory/Inventory.hpp"
#include <iostream>
#include <iomanip>

using namespace std;

Inventory::Inventory() {}
Inventory::~Inventory() {}

bool Inventory::addItem(Item* item, int amount) {
  // Cari slot yang sudah berisi item dengan ID sama dan belum full (max 64)
  for (auto& [pos, entry] : grid) {
    if (entry.first && entry.first->getId() == item->getId() && entry.second < 64) {
      int space = 64 - entry.second;
      int add = min(space, amount);
      entry.second += add;
      amount -= add;
      if (amount == 0) return true;
    }
  }

  // Tambahkan ke slot kosong jika masih ada sisa
  for (int r = 0; r < ROWS; ++r) {
    for (int c = 0; c < COLS; ++c) {
      pair<int, int> pos = {r, c};
      if (grid.find(pos) == grid.end()) {
        int add = min(64, amount);
        grid[pos] = {item, add};
        amount -= add;
        if (amount == 0) return true;
      }
    }
  }

  return false; // Inventory penuh
}

bool Inventory::removeItem(const string& itemId, int amount) {
  for (auto it = grid.begin(); it != grid.end(); ) {
    if (it->second.first && it->second.first->getId() == itemId) {
      if (it->second.second > amount) {
        it->second.second -= amount;
        return true;
      } else {
        amount -= it->second.second;
        it = grid.erase(it);
        if (amount <= 0) return true;
        continue;
      }
    }
    ++it;
  }
  return false; // Tidak cukup item
}

void Inventory::printInventory() const {
  cout << "> BACKPACK" << endl;
  cout << "    ===================[ Penyimpanan ]====================" << endl;
  cout << "       A     B     C     D" << endl;
  for (int r = 0; r < ROWS; ++r) {
    cout << "  " << setw(2) << setfill('0') << r + 1 << " |";
    for (int c = 0; c < COLS; ++c) {
      auto it = grid.find({r, c});
      if (it != grid.end()) {
        cout << " " << it->second.first->getId() << "(" << it->second.second << ") ";
      } else {
        cout << "       ";
      }
    }
    cout << "|" << endl;
  }
}

int Inventory::getEmptySlotCount() const {
  return ROWS * COLS - grid.size();
}

Inventory& Inventory::operator+(Item* item) {
  addItem(item);
  return *this;
}

bool Inventory::operator==(const Item& other) const {
  for (const auto& [pos, entry] : grid) {
    if (entry.first && entry.first->getId() == other.getId()) {
      return true;
    }
  }
  return false;
}