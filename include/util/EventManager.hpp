#ifndef EVENTMANAGER_HPP
#define EVENTMANAGER_HPP

#include "DialogueManager.hpp"

class EventManager {
    private:
        DialogueManager* dialogueManager;
    public:
        EventManager(DialogueManager* dm);
        void handleEvent(int eventID);
        /* Event ID
        1000 - 2999 : Interactibles 
        3000 - 4999 : Echo Memory
        5000 - 6999 : End (Mission)
        7000 - 7999 : Act End
        */
};

#endif