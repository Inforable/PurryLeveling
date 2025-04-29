#include "../../include/shop/Shop.hpp"
#include <iostream>
#include <fstream>
#include <sstream>

void Shop::loadShop(const string& path) {
    stockMap.clear();
    ifstream file(path);
    if (!file.is_open()) {
        cerr << "Error: Gagal membuka file: " << path << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        stringstream ss(line);
        string name, rarity;
        int price, stock;
        ss >> name >> rarity >> price >> stock;

        // Get the item from the database
        Item* item = nullptr;
        ItemDatabase db;
        for (const auto& [id, it] : db.getAllItems()) {
            if (it->getName() == name && it->getRarity() == rarity) {
                item = it;
                break;
            }
        }

        if (item) {
            stockMap[name] = new ShopEntry(item, price, stock);
        } else {
            cerr << "Error: Item tidak ditemukan di database: " << name << " " << rarity << endl;
        }
    }
}

void Shop::printShop() const {
    cout << "===================== SHOP ====================" << endl;
    for (const auto& [name, entry] : stockMap) {
        cout << "Item: " << name << ", Price: " << entry->price << ", Stock: " << entry->stock << endl;
    }
    cout << "===============================================" << endl;
}

bool Shop::hasItem(const string& id) const {
    return stockMap.count(id) > 0;
}

Item* Shop::getItem(const string& id) const {
    if (stockMap.count(id)) return stockMap.at(id)->item;
    return nullptr;
}

int Shop::getPrice(const string& id) const {
    if (stockMap.count(id)) return stockMap.at(id)->price;
    return -1; // Item not found
}

int Shop::getStock(const string& id) const {
    if (stockMap.count(id)) return stockMap.at(id)->stock;
    return -1; // Item not found
}