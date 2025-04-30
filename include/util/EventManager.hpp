#ifndef EVENTMANAGER_HPP
#define EVENTMANAGER_HPP

#include "DialogueManager.hpp"
#include "QuestManager.hpp"

class EventManager {
    private:
        DialogueManager* dialogueManager;
        QuestManager* questManager;
        std::string file, key;
    public:
        EventManager(DialogueManager* dm, QuestManager* qm);
        void handleEvent(int eventID, sf::RenderWindow& window);
        /* Event ID
        1000 - 2999 : Interactibles 
        3000 - 4999 : Echo Memory
        5000 - 6999 : End (Mission)
        7000 - 7999 : Act End
        */
        void completeQuest();
};

#endif