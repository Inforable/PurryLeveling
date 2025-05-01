#ifndef QUEST_HPP
#define QUEST_HPP

#include <string>
#include <vector>
#include <unordered_map>

enum class QuestStatus { Taken, NotTaken, Completed };

class Quest {
private:
    int questID;
    std::string questName;
    std::string dungeonKey;
    int level;
    std::string description;
    std::vector<std::string> objectives;
    std::vector<std::string> rewards;
    std::unordered_map<std::string, bool> objectiveProgress;
    QuestStatus status;

    bool available = false;
    bool everCompleted = false;

public:
    Quest();
    Quest(int qID,
          const std::string& name,
          const std::string& key,
          int lvl,
          const std::string& desc,
          const std::vector<std::string>& objs,
          const std::vector<std::string>& rwd);

    // getters
    int getID() const { return questID; }
    const std::string& getName() const { return questName; }
    const std::string& getKey() const { return dungeonKey; }
    int getLevel() const { return level; }
    const std::string& getDescription() const { return description; }
    const std::vector<std::string>& getObjectives() const { return objectives; }
    const std::vector<std::string>& getRewards() const { return rewards; }
    QuestStatus getStatus() const { return status; }
    bool hasEverCompleted() const { return everCompleted; }
    bool isAvailable() const { return available; }

    // setter
    void setStatus(QuestStatus s) { status = s; }
    void markEverCompleted()  { everCompleted = true; }
    void makeAvailable() { available = true; }

    // objective tracking
    void updateObjective(const std::string& obj, bool complete) {
        if (objectiveProgress.count(obj)) objectiveProgress[obj] = complete;
    }
    bool isAllObjectivesComplete() const {
        for (auto& p : objectiveProgress) if (!p.second) return false;
        return true;
    }
};

#endif // QUEST_HPP