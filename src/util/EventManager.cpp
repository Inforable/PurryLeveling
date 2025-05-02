#include "util/EventManager.hpp"
#include <iostream>

using namespace std;

EventManager::EventManager(DialogueManager* dm, QuestManager* qm, std::vector<std::unique_ptr<Character>>& p, std::unique_ptr<Character>& partner_)
    : dialogueManager(dm), questManager(qm), party(p), partner(partner_) {}

void EventManager::handleEvent(int eventID, sf::RenderWindow& window) {
    int& stage = triggerStage[eventID];
    bool doPre = (stage == 0);
    bool doPost = (stage == 1);
    stage = std::min(stage + 1, 2);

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
            key = "mission1_audio_log_wt-3";
            break;
        case 1001: //Act 1 - Chapter 2 - Distorted Relic
            key = "mission2_distorted_relic";
            break;
        case 1002: //Act 1 - Chapter 2 - Investigation
            key = "mission2_investigation";
            break;
        case 1003: //Act 1 - Chapter 3 - Partner Appearance
            key = "mission3_matoi_appearance";
            break;
        case 1004: //Act 1 - Chapter 3 - Relic Interaction
            key = "mission3_relic_interaction";
            break;
        case 1005: //Act 1 - Chapter 3 - Anomaly Detected
            key = "mission3_anomaly_detected";
            break;
        case 1006: //Act 1 - Chapter 6 - Landing
            key = "mission6_landing";
            break;
        case 3000: //Act 1 - Chapter 1 - Echo Fragment 1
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
        case 5000: //Act 1 - Chapter 1 - Post Combat
            file = "data/dialogue/act1/chapter1.json";
            key = "mission1_combat";
            break;
        case 5001: //Act 1 - Chapter 2 - Post Mob Combat
            file = "data/dialogue/act1/chapter2.json";
            key = "mission2_combat";
            break;
        case 5002: //Act 1 - Chapter 2 - Mini Boss Fight
            file = "data/dialogue/act1/chapter2.json";
            key = "mission2_mini_boss_fight";
            if (stage == 1) completeQuest();
            break;
        case 5003: //Act 1 - Chapter 3 - Post Mob Combat
            file = "data/dialogue/act1/chapter3.json";
            key = "mission3_combat";
            break;
        case 5004: //Act 1 - Chapter 3 - Boss Fight
            file = "data/dialogue/act1/chapter3.json";
            key = "mission3_boss_fight";
            break;
        case 5005: //Act 1 - Chapter 4 - Pre Mob Combat
            file = "data/dialogue/act1/chapter4.json";
            key = "mission4_combat";
            break;
        case 5006: //Act 1 - Chapter 4 - Boss Fight
            file = "data/dialogue/act1/chapter4.json";
            key = "mission4_boss_fight";
            if (stage == 1) completeQuest();
            break;
        case 5007: //Act 1 - Chapter 5 - Mob Fight
            file = "data/dialogue/act1/chapter5.json";
            key = "mission5_combat";
            break;
        case 5008: //Act 1 - Chapter 6 - Mob Fight
            file = "data/dialogue/act1/chapter6.json";
            key = "mission6_combat";
            break;
        case 5009: //Act 1 - Chapter 6 - Boss Fight
            file = "data/dialogue/act1/chapter6.json";
            key = "mission6_boss_fight";
            break;
        case 5010: //Act 1 - Chapter 6 - ???
            file = "data/dialogue/act1/chapter6.json";
            key = "mission6_???";
            break;
        case 7000: //Act 1 - Chapter 1 - End
            key = "mission1_end";
            completeQuest();
            //Quest Objective Complete
            break;
        case 7001: //Act 1 - Chapter 3 - End
            key = "mission3_end";
            completeQuest();
            //Quest Objective Complete
            break;
        case 7002: //Act 1 - Chapter 5 - End
            key = "mission5_end";
            completeQuest();
            //Quest Objective Complete
            break;
        case 7003: //Act 1 - Chapter 6 - Good End
            file = "data/dialogue/act1/chapter6.json";
            key = "good_ending";
            completeQuest();
            //Quest Objective Complete
            break;
        case 7004: //Act1 - Chapter 6 - Bad End
            file = "data/dialogue/act1/chapter6.json";
            key = "bad_ending";
            completeQuest();
            //Quest Objective Complete
            break;
        default:
            break;
    }

    if (eventID > -1)
    {
        dialogueManager->loadDialogueFromFile(file);

        std::string playKey;
        if (doPre) {
            // first try the pre-suffix, then fallback to the base
            if      (dialogueManager->hasDialogueKey(key + "_pre"))
                playKey = key + "_pre";
            else if (dialogueManager->hasDialogueKey(key))
                playKey = key; 
        }
        else if (doPost) {
            // only try the post-suffix; no fallback to base here
            if (dialogueManager->hasDialogueKey(key + "_post"))
                playKey = key + "_post";
        }
        // else (stage >= 2) → do nothing

        // 5) If we found something, show it
        if (!playKey.empty()) {
            dialogueManager->startDialogue(playKey);
            dialogueManager->layout(window);
        }
    }
}

void EventManager::completeQuest() { questManager->completeQuest(questManager->getLastSelectedQuest()); cout << "Quest Completed: " << questManager->getLastSelectedQuest() << endl; }

void EventManager::createPartner() {
    partner = std::make_unique<Mage>("Matoi");
    partner->initIdleFromSheet("assets/images/unit/character/mage/Mage-Idle.png", 21, 21, 4, 21, 21, 6.f, 75.f);
    partner->setLevel(15);
    partnerEverCreated = true;
}

void EventManager::partnerJoined(sf::RenderWindow& window) {
    if (!partner) createPartner(); //only called once

    if (partner) {
        bool already_in_party = std::any_of(
            party.begin(), party.end(),
            [&](auto const& member){
                return member.get() == partner.get();
            }
        );

        if (!already_in_party) { //only put into party if partner isn't in the party yet
            party.push_back(std::move(partner));
        }
    }
    
    dialogueManager->loadDialogueFromFile("data/dialogue/dungeon/visit_chamber.json");
    dialogueManager->startDialogue("matoi_joined");
    dialogueManager->layout(window);
}

void EventManager::partnerLeft(sf::RenderWindow& window) { 
    party.pop_back();
    dialogueManager->loadDialogueFromFile("data/dialogue/dungeon/visit_chamber.json");
    dialogueManager->startDialogue("matoi_left");
    dialogueManager->layout(window);
}