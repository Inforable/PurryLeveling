#include "../../include/item/ItemDatabase.hpp"
#include "../../include/item/Weapon.hpp"
#include "../../include/item/HeadArmor.hpp"
#include "../../include/item/BodyArmor.hpp"
#include "../../include/item/FootArmor.hpp"
#include "../../include/item/Potion.hpp"
#include "../../include/item/Pendant.hpp"

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>

using namespace std;

map<string, Item*> ItemDatabase::itemMap;
vector<string> ItemDatabase::itemOrderbyLine;
map<string, Item*> ItemDatabase::itemNameMap;

float ItemDatabase::getMultiplier(const string& rarity) {
    if (rarity == "E") return 1.0f;
    if (rarity == "D") return 1.2f;
    if (rarity == "C") return 1.5f;
    if (rarity == "B") return 2.0f;
    if (rarity == "A") return 3.0f;
    if (rarity == "S") return 6.0f;
    return 1.0f;
}

void ItemDatabase::loadItem(const string& path) {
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
        string id, name, type, rarity;
        int basePhysical, baseMagical;
        string eff1, eff2, eff3;

        ss >> id >> name >> type >> rarity >> basePhysical >> baseMagical >> eff1 >> eff2 >> eff3;

        float multiplier = getMultiplier(rarity);
        int valuePhysical = static_cast<int>(basePhysical * multiplier);
        int valueMagical = static_cast<int>(baseMagical * multiplier);

        vector<string> effects;
        if (eff1 != "-") effects.push_back(eff1);
        if (eff2 != "-") effects.push_back(eff2);
        if (eff3 != "-") effects.push_back(eff3);

        Item* item = nullptr;
        std::vector<std::shared_ptr<Effect>> effects_;

        if (type == "Weapon") {
            item = new Weapon(id, name, rarity, basePhysical, baseMagical, valuePhysical, valueMagical, effects_);
        }
        else if (type == "Potion") {
            item = new Potion(id, name, rarity, basePhysical, baseMagical, valuePhysical, valueMagical,  effects_);
        }
        else if (type == "Pendant") {
            item = new Pendant(id, name, rarity, basePhysical, baseMagical, valuePhysical, valueMagical,  effects_);
        }
        else if (type == "Armor_Head") {
            item = new HeadArmor(id, name, rarity, basePhysical, baseMagical, valuePhysical, valueMagical,  effects_);
        }
        else if (type == "Armor_Body") {
            item = new BodyArmor(id, name, rarity, basePhysical, baseMagical, valuePhysical, valueMagical,  effects_);
        }
        else if (type == "Armor_Foot") {
            item = new FootArmor(id, name, rarity, basePhysical, baseMagical, valuePhysical, valueMagical,  effects_);
        }

        if (item != nullptr) {
            itemMap[id] = item;
            itemNameMap[name] = item;
            itemOrderbyLine.push_back(id);
        }
    }

    file.close();
}

Item* ItemDatabase::getItem(const string& id) {
    if (itemMap.count(id)) return itemMap[id];
    return nullptr;
}

Item* ItemDatabase::getItemByName(const string& name) {
    if (itemNameMap.count(name)) return itemNameMap[name];
    return nullptr;
}

const map<string, Item*>& ItemDatabase::getAllItems() {
    return itemMap;
}

const vector<string>& ItemDatabase::getItemOrderbyLine() {
    return itemOrderbyLine;
}

void ItemDatabase::saveItem(std::ostream& out) {
    for (const auto& id : itemOrderbyLine) {
        const Item* item = getItem(id);
        if (!item) continue;
        out << item->getId() << " "
            << item->getName() << " "
            << item->getType() << " "
            << item->getRarity() << " "
            << item->getBaseValuePhysical() << " "
            << item->getBaseValueMagical() << " ";
        const auto& effects = item->getEffects();
        for (int i = 0; i < 3; ++i) {
            out << (i < effects.size() ? effects[i]->getName() : "-") << " ";
        }
        out << "\n";
    }
}

void ItemDatabase::printItem() {
    for (const auto& id : itemOrderbyLine) {
        Item* item = getItem(id);
        if (item) {
            cout << "ID: " << item->getId() << endl;
            cout << "Name: " << item->getName() << endl;
            cout << "Type: " << item->getType() << endl;
            cout << "Rarity: " << item->getRarity() << endl;
            string type = item->getType();
            if (type == "Weapon") {
                cout << "Base Stats: "<< item->getBaseValuePhysical() << " STR, " << item->getBaseValueMagical() << " INT" << endl;
                cout << "Final Stats: " << item->getFinalValuePyhsical() << " STR, " << item->getFinalValueMagical() << " INT" << endl;
            }
            else if (type == "Armor_Head" || type == "Armor_Body" || type == "Armor_Foot") {
                cout << "Base Stats: "<< item->getBaseValuePhysical() << " ARM, " << item->getBaseValueMagical() << " WRD" << endl;
                cout << "Final Stats: " << item->getFinalValuePyhsical() << " ARM, " << item->getFinalValueMagical() << " WRD" << endl;
            }
            else if (type == "Potion") {
                cout << "Base Stats: "<< item->getBaseValuePhysical() << " HP, " << item->getBaseValueMagical() << " MP" << endl;
                cout << "Final Stats: " << item->getFinalValuePyhsical() << " HP, " << item->getFinalValueMagical() << " MP" << endl;
            }
            else if (type == "Pendant") {
                cout << "Base Stats: "<< item->getBaseValuePhysical() << " HP_Regen, " << item->getBaseValueMagical() << " MP_Regen" << endl;
                cout << "Final Stats: " << item->getFinalValuePyhsical() << " HP_Regen, " << item->getFinalValueMagical() << " MP_Regen" << endl;
            }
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

void ItemDatabase::clear() {
    for (auto& pair : itemMap) {
        delete pair.second;
    }
    itemMap.clear();
    itemNameMap.clear();
    itemOrderbyLine.clear();
}