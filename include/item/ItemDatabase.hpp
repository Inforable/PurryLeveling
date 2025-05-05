#ifndef ITEM_DATABASE_HPP
#define ITEM_DATABASE_HPP

#include "Item.hpp"
#include <map>

class ItemDatabase {
private:
    static std::map<std::string, Item*> itemMap;
    static std::map<std::string, Item*> itemNameMap;
    static std::vector<std::string> itemOrderbyLine;

    static float getMultiplier(const std::string& rarity);
public:
    // Load item
    static void loadItem(const std::string& path);

    // Getter
    static Item* getItem(const std::string& id);
    static Item* getItemByName(const std::string& name);
    static const std::map<std::string, Item*>& getAllItems(); // Return all items order by ID
    static const std::vector<std::string>& getItemOrderbyLine(); // Return all items order by line

    static void saveItem(std::ostream& out);

    // Print
    static void printItem();

    // Clear
    static void clear();
};

#endif