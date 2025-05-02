#ifndef EVENTMANAGER_HPP
#define EVENTMANAGER_HPP

#include "DialogueManager.hpp"
#include "QuestManager.hpp"
#include "unit/character/Mage.hpp"

class EventManager {
    private:
        DialogueManager& dialogueManager;
        QuestManager& questManager;
        std::vector<std::unique_ptr<Character>>& party;
        std::unique_ptr<Character>& partner;
        std::string file, key;
        std::unordered_map<int,int> triggerStage;
        bool partnerEverCreated = false;
    public:
        EventManager(DialogueManager& dm, QuestManager& qm, std::vector<std::unique_ptr<Character>>& p, std::unique_ptr<Character>& partner_);
        void handleEvent(int eventID, sf::RenderWindow& window);
        /* Event ID
        0 - 999     : Intro
        1000 - 2999 : Interactibles 
        3000 - 4999 : Echo Memory
        5000 - 6999 : Battle Dialogues
        7000 - 7999 : End Mission
        */
        void completeQuest();
        void createPartner();
        void partnerJoined(sf::RenderWindow& window);
        void partnerLeft(sf::RenderWindow& window);
};

#endif