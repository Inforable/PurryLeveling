#ifndef QUEST_HPP
#define QUEST_HPP

#include <string>

enum class QuestStatus { Available, Taken, Active, Completed };

class Quest {
    private:
        std::string questName;
        std::string dungeonKey;
        std::string description;
        std::vector<std::string> objectives;
        std::vector<std::string> rewards;
        std::unordered_map<std::string, bool> objectiveProgress;

        int questID;
        int level;

        QuestStatus status = QuestStatus::Available;
    public:
        Quest();
        Quest(int qID, std::string name, std::string key);

        void setStatus(const QuestStatus& s) { status = s; }

        int getID() const { return questID; }
        std::string getName() const { return questName; }
        std::string getKey() const { return dungeonKey; }

        bool checkAllObjectives() const {
            return std::all_of(objectiveProgress.begin(), objectiveProgress.end(),
                               [](auto &p){ return p.second; });
          }
};

#endif