#include "EventChamber.hpp"
#include <iostream>

using namespace std;

EventChamber::EventChamber()
    : Chamber('E', false, false, false, false), isTriggered(false), eventID(1000), onEventTriggeredCallback(nullptr) {
        this->setIsRevealed(false);
}

EventChamber::EventChamber(int eID, function<void(int)> callback, int branchID)
    : Chamber('E', false, false, false, false, branchID), isTriggered(false), eventID(eID), onEventTriggeredCallback(callback) {
        this->setIsRevealed(false);
}

EventChamber::~EventChamber() {}

void EventChamber::triggerEvent() {
    if (!isTriggered) {
        cout << "You have triggered an event!" << endl;
        if (onEventTriggeredCallback) onEventTriggeredCallback(eventID);
        else cout << "No event handler assigned." << endl;
        isTriggered = true;
    } else cout << "Event is already triggered." << endl;
}

void EventChamber::visitChamber(){
    if (!isVisited) setIsVisited(true);
    if (isTriggered) cout << "You have entered an Event Chamber, but the event is already viewed." << endl;
    else {
        cout << "You have entered an Event Chamber!" << endl;
        triggerEvent();
    }
}