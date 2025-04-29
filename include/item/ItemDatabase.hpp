#ifndef ITEM_DATABASE_HPP
#define ITEM_DATABASE_HPP

#include "Item.hpp"
#include <map>

class ItemDatabase {
private:
    static map<string, Item*> itemMap;
    static map<string, Item*> itemNameMap;
    static vector<string> itemOrderbyLine;

    static float getMultiplier(const string& rarity);
public:
    // Load item
    static void loadItem(const string& path);

    // Getter
    static Item* getItem(const string& id);
    static Item* getItemByName(const string& name);
    static const map<string, Item*>& getAllItems(); // Return all items order by ID
    static const vector<string>& getItemOrderbyLine(); // Return all items order by line

    // Print
    static void printItem();

    // Clear
    static void clear();
};

#endif