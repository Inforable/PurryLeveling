#include <iostream>
#include "../include/item/ItemDatabase.hpp"

int main() {
    // load item
    ItemDatabase db;
    db.loadItem("config/item.txt");
    db.printItem();
    cout << endl;
    db.clear();
}