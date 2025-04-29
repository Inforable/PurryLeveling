#ifndef EVENTCHAMBER_HPP
#define EVENTCHAMBER_HPP

#include "Chamber.hpp"
#include <functional>

class EventChamber : public Chamber {
private:
    bool isTriggered;
    int eventID;
public:
    EventChamber();
    EventChamber(int eID, int branchID);
    ~EventChamber();
    void triggerEvent();
    int getEventID() const { return eventID; }
    void visitChamber() override;
};

#endif