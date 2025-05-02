#ifndef EVENTMANAGER_HPP
#define EVENTMANAGER_HPP

#include "DialogueManager.hpp"
#include "QuestManager.hpp"
#include "unit/Unit.hpp"

class EventManager {
    private:
        DialogueManager& dialogueManager;
        QuestManager& questManager;
        
        std::string file, key;
        std::unordered_map<int,int> triggerStage;
    public:
        EventManager(DialogueManager& dm, QuestManager& qm);
        void handleEvent(int eventID, sf::RenderWindow& window);
        /* Event ID
        0 - 999     : Intro
        1000 - 2999 : Interactibles 
        3000 - 4999 : Echo Memory
        5000 - 6999 : Battle Dialogues
        7000 - 7999 : End Mission
        */
        void completeQuest();
        void partnerJoined();
};

#endif