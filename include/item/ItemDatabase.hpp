#ifndef ITEM_DATABASE_HPP
#define ITEM_DATABASE_HPP

#include "Item.hpp"
#include <map>

class ItemDatabase {
private:
    static map<string, Item*> itemMap;
    static vector<string> itemOrderbyLine;

public:
    static void loadItem(const string& path);
    static Item* getItem(const string& id);

    static const map<string, Item*>& getAllItems(); // Return all items order by ID
    static const vector<string>& getItemOrderbyLine(); // Return all items order by line

    void printItem() const;
};

#endif