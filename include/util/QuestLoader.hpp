#ifndef QUEST_LOADER_HPP
#define QUEST_LOADER_HPP

#include "util/QuestManager.hpp"
#include "quest/Quest.hpp"
#include <nlohmann/json.hpp>
#include <fstream>

inline void loadQuestsFromFile(const std::string& filename, QuestManager& qm) {
    std::ifstream in{ filename };
    if (!in.is_open()) {
        throw std::runtime_error("Could not open " + filename);
    }

    nlohmann::json j;
    in >> j;

    for (auto& item : j) {
        int   id          = item.at("id").get<int>();
        auto  title       = item.at("title").get<std::string>();
        auto  location    = item.at("location").get<std::string>();
        int   level       = item.at("level").get<int>();
        auto  desc        = item.at("description").get<std::string>();
        auto  objectives  = item.at("objectives").get<std::vector<std::string>>();
        auto  rewards     = item.at("rewards").get<std::vector<std::string>>();

        qm.addQuest( Quest{
            id, title, location, level,
            desc, objectives, rewards
        } );
    }
}

#endif