#include "EventManager.hpp"
#include <iostream>

using namespace std;

EventManager::EventManager(DialogueManager* dm)
    : dialogueManager(dm) {}

void EventManager::handleEvent(int eventID) {
    switch (eventID) {
        case 1000: //Act 1 - Chapter 1 - Crashed Warden Drone
            dialogueManager->startDialogue("mission1_audio_log_wt-3");
            break;
        case 1001: //Act 1 - Chapter 2 - Distorted Relic
            dialogueManager->startDialogue("mission2_distorted_relic");
            break;
        case 1002: //Act 1 - Chapter 2 - Investigation
            dialogueManager->startDialogue("mission2_investigation");
            break;
        case 1003: //Act 1 - Chapter 3 - Partner Appearance
            dialogueManager->startDialogue("mission3_mira_appearance");
            break;
        case 1004: //Act 1 - Chapter 3 - Relic Interaction
            dialogueManager->startDialogue("mission3_relic_interaction");
            break;
        case 1005: //Act 1 - Chapter 3 - Anomaly Detected
            dialogueManager->startDialogue("mission3_anomaly_detected");
            break;
        case 3000: //Act 1 - Chapter 1 - Echo Fragment 1
            dialogueManager->startDialogue("e-a1-1");
            break;
        case 3001: //Act 1 - Chapter 2 - Echo Fragment 2
            dialogueManager->startDialogue("e-a1-2");
            break;
        case 3002: //Act 1 - Chapter 3 - Echo Fragment 3
            dialogueManager->startDialogue("mission3_echo_memory");
            break;
        case 3003: //Act 1 - Chapter 5 - Echo Fragment 4
            dialogueManager->startDialogue("mission5_echo_memory");
            break;
        case 5000: //Act 1 - Chapter 1 - Mission End
            dialogueManager->startDialogue("mission1_end");
            //Quest Objective Complete
            break;
        case 5001: //Act 1 - Chapter 2 - Mission End
            dialogueManager->startDialogue("mission2_end");
            //Quest Objective Complete
            break;
        case 5002: //Act 1 - Chapter 3 - Mission End
            dialogueManager->startDialogue("mission3_end");
            //Quest Objective Complete
            break;
        case 5003: //Act 1 - Chapter 4 - Mission End
            dialogueManager->startDialogue("mission4_end");
            //Quest Objective Complete
            break;
        case 5004: //Act 1 - Chapter 5 - Mission End
            dialogueManager->startDialogue("mission5_end");
            //Quest Objective Complete
            break;
        case 7000: //Act 1 - Chapter 6 - Good End
            dialogueManager->startDialogue("good_ending");
            //Quest Objective Complete
            break;
        case 7001: //Act 1 - Chapter 6 - Bad End
            dialogueManager->startDialogue("bad_ending");
            //Quest Objective Complete
            break;
    }
}