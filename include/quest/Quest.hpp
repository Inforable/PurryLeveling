#ifndef QUEST_HPP
#define QUEST_HPP

#include <string>

class Quest {
    private:
        std::string questName;
        std::string dungeonKey;
        
        bool isTaken;
        bool isActive;
        bool isCompleted;

        int questID;
    public:
        Quest();
        Quest(int qID, std::string name, std::string key);

        void setTaken() { isTaken = true; }
        void setActive() { isActive = true; }
        void setCompleted() { isCompleted = true; }

        int getID() const { return questID; }
        std::string getName() const { return questName; }
        std::string getKey() const { return dungeonKey; }
};

#endif