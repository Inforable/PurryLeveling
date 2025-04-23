#include <iostream>
#include "../include/item/ItemDatabase.hpp"
#include "../include/shop/Shop.hpp"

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
}