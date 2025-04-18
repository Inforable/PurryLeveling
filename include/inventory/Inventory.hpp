#ifndef _INVENTORY_HPP
#define _INVENTORY_HPP

#include "item/Item.hpp"
#include <map>
#include <string>
#include <utility>

class Inventory {
private:
  static const int ROWS = 8;
  static const int COLS = 4;

  // grid[row, col] = {Item*, quantity}
  std::map<std::pair<int, int>, std::pair<Item*, int>> grid;

public:
  Inventory();
  ~Inventory();

  bool addItem(Item* item, int amount = 1);
  bool removeItem(const std::string& itemId, int amount = 1);
  void printInventory() const;
  int getEmptySlotCount() const;

  // Overload operator + untuk menambah item
  Inventory& operator+(Item* item);
  // Overload operator == untuk membandingkan item (by ID)
  bool operator==(const Item& other) const;
};

#endif