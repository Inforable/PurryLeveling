#include "util/EventManager.hpp"
#include <iostream>

using namespace std;

EventManager::EventManager(DialogueManager* dm, QuestManager* qm)
    : dialogueManager(dm), questManager(qm) {}

void EventManager::handleEvent(int eventID, sf::RenderWindow& window) {
    switch (eventID) {
        case 0: //Act 1 - Chapter 1 - Intro
            file = "data/dialogue/act1/chapter1.json";
            key = "mission1_intro";
            break;
        case 1: //Act 1 - Chapter 2 - Intro
            file = "data/dialogue/act1/chapter2.json";
            key = "mission2_intro";
            break;
        case 2: //Act 1 - Chapter 3 - Intro
            file = "data/dialogue/act1/chapter3.json";
            key = "mission3_intro";
            break;
        case 3: //Act 1 - Chapter 4 - Intro
            file = "data/dialogue/act1/chapter4.json";
            key = "mission4_intro";
            break;
        case 4: //Act 1 - Chapter 5 - Intro
            file = "data/dialogue/act1/chapter5.json";
            key = "mission5_intro";
            break;
        case 5: //Act 1 - Chapter 6 - Intro
            file = "data/dialogue/act1/chapter6.json";
            key = "mission6_intro";
            break;
        case 1000: //Act 1 - Chapter 1 - Crashed Warden Drone
            file = "data/dialogue/act1/chapter1.json";
            key = "mission1_audio_log_wt-3";
            break;
        case 1001: //Act 1 - Chapter 2 - Distorted Relic
            key = "mission2_distorted_relic";
            break;
        case 1002: //Act 1 - Chapter 2 - Investigation
            key = "mission2_investigation";
            break;
        case 1003: //Act 1 - Chapter 3 - Partner Appearance
            key = "mission3_mira_appearance";
            break;
        case 1004: //Act 1 - Chapter 3 - Relic Interaction
            key = "mission3_relic_interaction";
            break;
        case 1005: //Act 1 - Chapter 3 - Anomaly Detected
            key = "mission3_anomaly_detected";
            break;
        case 3000: //Act 1 - Chapter 1 - Echo Fragment 1
            file = "data/dialogue/act1/chapter1.json";
            key = "e-a1-1";
            break;
        case 3001: //Act 1 - Chapter 2 - Echo Fragment 2
            key = "e-a1-2";
            break;
        case 3002: //Act 1 - Chapter 3 - Echo Fragment 3
            key = "mission3_echo_memory";
            break;
        case 3003: //Act 1 - Chapter 5 - Echo Fragment 4
            key = "mission5_echo_memory";
            break;
        case 5000: //Act 1 - Chapter 1 - Mission End
            file = "data/dialogue/act1/chapter1.json";
            key = "mission1_end";
            completeQuest();
            //Quest Objective Complete
            break;
        case 5001: //Act 1 - Chapter 2 - Mission End
            key = "mission2_end";
            completeQuest();
            //Quest Objective Complete
            break;
        case 5002: //Act 1 - Chapter 3 - Mission End
            key = "mission3_end";
            completeQuest();
            //Quest Objective Complete
            break;
        case 5003: //Act 1 - Chapter 4 - Mission End
            key = "mission4_end";
            completeQuest();
            //Quest Objective Complete
            break;
        case 5004: //Act 1 - Chapter 5 - Mission End
            key = "mission5_end";
            completeQuest();
            //Quest Objective Complete
            break;
        case 7000: //Act 1 - Chapter 6 - Good End
            key = "good_ending";
            completeQuest();
            //Quest Objective Complete
            break;
        case 7001: //Act 1 - Chapter 6 - Bad End
            key = "bad_ending";
            completeQuest();
            //Quest Objective Complete
            break;
    }

    dialogueManager->loadDialogueFromFile(file);
    cout << file << endl;
    dialogueManager->startDialogue(key);
    dialogueManager->layout(window);
    cout << key << endl;
}

void EventManager::completeQuest() { questManager->completeQuest(questManager->getLastSelectedQuest()); cout << "Quest Completed: " << questManager->getLastSelectedQuest() << endl; }