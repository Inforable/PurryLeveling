#include <iostream>
#include "../include/item/ItemDatabase.hpp"
#include "../include/shop/Shop.hpp"

int main() {
    // load item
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
}