#ifndef SHOP_HPP
#define SHOP_HPP

#include "../item/Item.hpp"
#include "../item/ItemDatabase.hpp"
#include <map>
#include <string>

using namespace std;

class ShopEntry {
public:
    Item* item;
    int price;   
    int stock;  

    ShopEntry(Item* item, int price, int stock);
};

class Shop {
private:
    map<string, ShopEntry*> stockMap; 

public:
    Shop();
    ~Shop();

    void loadShop(const string& path); 
    void printShop() const;            
    bool hasItem(const string& name) const;
    bool buyItem(const string& name);  // beli 1 item
    int getPrice(const string& name) const;
    int getStock(const string& name) const;
    Item* getItem(const string& name) const;
    vector<Item*> getAllItems() const;

    void clear();
};

#endif
