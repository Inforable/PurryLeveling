#ifndef SHOP_HPP
#define SHOP_HPP

#include "../item/Item.hpp"
#include "../item/ItemDatabase.hpp"
#include <map>
#include <string>

using namespace std;

// ShopEntry: 1 barang di shop
class ShopEntry {
public:
    Item* item;   // Pointer ke item
    int price;    // Harga jual
    int stock;    // Sisa stok

    ShopEntry(Item* item, int price, int stock);
};

// Shop: daftar semua barang
class Shop {
private:
    map<string, ShopEntry*> stockMap; // key = item name

public:
    Shop();
    ~Shop();

    void loadShop(const string& path); // load dari shop.txt
    void printShop() const;            // tampilkan semua barang
    bool hasItem(const string& name) const;
    bool buyItem(const string& name);  // beli 1 item
    int getPrice(const string& name) const;
    int getStock(const string& name) const;
    Item* getItem(const string& name) const;

    void clear(); // hapus semua memory
};

#endif
