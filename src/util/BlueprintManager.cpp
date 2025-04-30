// BlueprintManager.cpp
#include "util/BlueprintManager.hpp"
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>

using namespace std;
using json = nlohmann::json;

BlueprintManager& BlueprintManager::instance() {
    static BlueprintManager mgr;
    return mgr;
}

bool BlueprintManager::loadMissionBlueprint(int missionId,
                                            std::string const& filePath)
{
    std::ifstream in(filePath);
    if (!in.is_open()) return false;

    json j;
    try {
        in >> j;
    } catch (...) {
        return false;
    }
    
    std::vector<ChamberBlueprint> rooms;
    for (auto& r : j.at("rooms")) {
        std::string ts = r.at("type").get<std::string>();
        char t = ts.empty() ? '?' : ts[0];
        rooms.push_back({
            r.at("x").get<int>(),
            r.at("y").get<int>(),
            t,
            r.value("eID",       0),
            r.value("branchID",  0),
            r.value("up",        false),
            r.value("down",      false),
            r.value("left",      false),
            r.value("right",     false),
            r.value("isExit",     false)
        });
    }

    blueprints_[missionId] = std::move(rooms);
    return true;
}

void BlueprintManager::loadAll() {
    // Example hard-coded mapping; adjust to your filenames
    if(loadMissionBlueprint(1, "data/blueprints/act1/chapter1.json")) cout << "Success Mission 1" << endl;
    if(loadMissionBlueprint(2, "data/blueprints/act1/chapter2.json")) cout << "Success Mission 2" << endl;
    if(loadMissionBlueprint(3, "data/blueprints/act1/chapter3.json")) cout << "Success Mission 3" << endl;
    if(loadMissionBlueprint(4, "data/blueprints/act1/chapter4.json")) cout << "Success Mission 4" << endl;
    if(loadMissionBlueprint(5, "data/blueprints/act1/chapter5.json")) cout << "Success Mission 5" << endl;
    if(loadMissionBlueprint(6, "data/blueprints/act1/chapter6.json")) cout << "Success Mission 6" << endl;
    // …and so on for each mission…
}

const std::vector<ChamberBlueprint>&
BlueprintManager::getBlueprint(int missionId) const
{
    auto it = blueprints_.find(missionId);
    if (it == blueprints_.end())
        throw std::out_of_range("Blueprint for mission " +
                                std::to_string(missionId) + " not loaded");
    return it->second;
}
