#include "../../include/item/ItemDatabase.hpp"
#include "../../include/item/Weapon.hpp"
#include "../../include/item/Armor.hpp"
#include "../../include/item/Potion.hpp"
#include "../../include/item/Pendant.hpp"

#include <iostream>
#include <fstream>
#include <sstream>

map<string, Item*> ItemDatabase::itemMap;
vector<string> ItemDatabase::itemOrderbyLine;

void ItemDatabase::loadItem(const string& path) {
    itemMap.clear();
    itemOrderbyLine.clear();
    ifstream file(path);
    if (!file.is_open()) {
        cerr << "Error: Gagal membuka file: " << path << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        stringstream ss(line);
        string id, name, type, rarity, effect1, effect2, effect3;
        int baseValue;
        ss >> id >> name >> type >> rarity >> baseValue >> effect1 >> effect2 >> effect3;

        vector<string> effects;
        if (effect1 != "-") effects.push_back(effect1);
        if (effect2 != "-") effects.push_back(effect2);
        if (effect3 != "-") effects.push_back(effect3);

        Item* item = nullptr;
        if (type == "Weapon") {
            item = new Weapon(id, name, rarity, baseValue, effects);
        } else if (type == "Armor") {
            item = new Armor(id, name, rarity, baseValue, effects);
        } else if (type == "Potion") {
            item = new Potion(id, name, rarity, baseValue, effects);
        } else if (type == "Pendant") {
            item = new Pendant(id, name, rarity, baseValue, effects);
        } else {
            cerr << "Error: Tipe item tidak dikenal: " << type << endl;
        }

        if (item != nullptr) {
            itemMap[id] = item;
            itemOrderbyLine.push_back(id);
        }
    }

    file.close();
}

Item* ItemDatabase::getItem(const string& id) {
    if (itemMap.count(id)) return itemMap[id];
    return nullptr;
}

const map<string, Item*>& ItemDatabase::getAllItems() {
    return itemMap;
}

const vector<string>& ItemDatabase::getItemOrderbyLine() {
    return itemOrderbyLine;
}

void ItemDatabase::printItem() const {
    for (const auto& id : itemOrderbyLine) {
        Item* item = getItem(id);
        if (item) {
            cout << "ID: " << item->getId() << endl;
            cout << "Name: " << item->getName() << endl;
            cout << "Type: " << item->getType() << endl;
            cout << "Rarity: " << item->getRarity() << endl;
            cout << "Base Value: " << item->getBaseValue() << endl;
            cout << "Effects: ";
            const auto& effects = item->getEffects();
            for (size_t i = 0; i < effects.size(); ++i) {
                cout << effects[i];
                if (i < effects.size() - 1) cout << ", ";
            }
            cout << endl;
        }
        cout << "=============================================================" << endl;
    }
}