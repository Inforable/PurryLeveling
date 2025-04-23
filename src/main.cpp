#include <iostream>
#include "../include/item/ItemDatabase.hpp"

int main() {
    ItemDatabase::loadItem("config/item.txt");

    std::cout << "=================== LIST ITEM YANG ADA ===================" << endl;
    for (const auto& id : ItemDatabase::getItemOrderbyLine()) {
        Item* item = ItemDatabase::getItem(id);
        if (!item) continue;

        cout << "ID: " << item->getId() << endl;
        cout << "Name: " << item->getName() << endl;
        cout << "Type: " << item->getType() << endl;
        cout << "Rarity: " << item->getRarity() << endl;
        cout << "Base Value: " << item->getBaseValue() << endl;
        cout << "Effects: ";

        const auto& effects = item->getEffects();
        if (!effects.empty()) {
            for (size_t i = 0; i < effects.size(); ++i) {
                cout << effects[i];
                if (i < effects.size() - 1) cout << ", ";
            }
        }
        cout << endl;
        cout << "=============================================================" << endl;
    }
}