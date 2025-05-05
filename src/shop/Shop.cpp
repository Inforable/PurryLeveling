#include "../../include/shop/Shop.hpp"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

// Constructor ShopEntry
ShopEntry::ShopEntry(Item* item, int price, int stock)
    : item(item), price(price), stock(stock) {}

// Constructor Shop
Shop::Shop() {}

// Destructor Shop
Shop::~Shop() {
    clear();
}

// Clear semua memory
void Shop::clear() {
    for (auto& pair : stockMap) {
        delete pair.second;
    }
    stockMap.clear();
}

// Load dari shop.txt
void Shop::loadShop(const string& path) {
    clear();
    ifstream file(path);
    if (!file.is_open()) {
        cerr << "Gagal membuka file: " << path << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        stringstream ss(line);
        string name, rarity;
        int price, stock;

        ss >> name >> rarity >> price >> stock;

        Item* item = ItemDatabase::getItemByName(name);
        if (item == nullptr) {
            cerr << "Item tidak ditemukan di ItemDatabase: " << name << endl;
            continue;
        }

        ShopEntry* entry = new ShopEntry(item, price, stock);
        stockMap[name] = entry;
    }

    file.close();
}

// Print isi shop
void Shop::printShop() const {
    cout << "=== Shop ===" << endl;
    for (const auto& [name, entry] : stockMap) {
        cout << "Name: " << entry->item->getName()
             << " | Rarity: " << entry->item->getRarity()
             << " | Price: " << entry->price
             << " | Stock: " << entry->stock
             << endl;
    }
}

// Cek ada item
bool Shop::hasItem(const string& name) const {
    return stockMap.count(name) > 0;
}

// Beli item
bool Shop::buyItem(const string& name, int quantity) {
    if (!hasItem(name)) return false;
    ShopEntry* entry = stockMap[name];
    if (entry->stock < quantity) return false;
    entry->stock -= quantity;
    return true;
}

// Get harga item
int Shop::getPrice(const string& name) const {
    if (!hasItem(name)) return -1;
    return stockMap.at(name)->price;
}

// Get stock item
int Shop::getStock(const string& name) const {
    if (!hasItem(name)) return -1;
    return stockMap.at(name)->stock;
}

// Get pointer ke Item
Item* Shop::getItem(const string& name) const {
    if (!hasItem(name)) return nullptr;
    return stockMap.at(name)->item;
}

int Shop::getSellPrice(const string& name) const {
    auto it = stockMap.find(name);
    if (it != stockMap.end()) {
        return static_cast<int>(it->second->price * 0.7);
    }
}

vector<Item*> Shop::getAllItems() const {
    vector<Item*> result;
    for (const auto& [name, entry] : stockMap) {
        result.push_back(entry->item);
    }
    return result;
}

void Shop::copyShop(const Shop& other) {
    clear();
    for (const auto& [name, entry] : other.stockMap) {
        stockMap[name] = new ShopEntry(entry->item, entry->price, entry->stock);
    }
}

void Shop::saveShop(std::ostream& out) const {
    for (const auto& [name, entry] : stockMap) {
        out << entry->item->getName() << " "
            << entry->item->getRarity() << " "
            << entry->price << " "
            << entry->stock << "\n";
    }
}
