#ifndef SHOP_HPP
#define SHOP_HPP

#include <map>
#include <string>
#include "../item/Item.hpp"
#include "../item/ItemDatabase.hpp"

class ShopEntry {
public:
    Item* item;
    int price;
    int stock;

    ShopEntry(Item* item, int price, int stock)
        : item(item), price(price), stock(stock) {}
};

class Shop {
private:
    map<string, ShopEntry*> stockMap;

public:
    void loadShop(const string& path);

    void printShop() const;

    bool hasItem(const string& id) const;
    Item* getItem(const string& id) const;
    int getPrice(const string& id) const;
    int getStock(const string& id) const;
};

#endif