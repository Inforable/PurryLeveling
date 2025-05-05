#ifndef SHOP_HPP
#define SHOP_HPP

#include "../item/Item.hpp"
#include "../item/ItemDatabase.hpp"
#include <map>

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
    bool hasItem(const string& name) const;

    void loadShop(const string& path); 
    void printShop() const;            
    bool buyItem(const string& name, int quantity = 1);
    int getPrice(const string& name) const;
    int getStock(const string& name) const;
    int getSellPrice(const string& name) const;
    Item* getItem(const string& name) const;
    vector<Item*> getAllItems() const;
    void copyShop(const Shop& other);
    void saveShop(std::ostream& out) const;

    void clear();
};

#endif
