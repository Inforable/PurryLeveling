#ifndef EVENTCHAMBER_HPP
#define EVENTCHAMBER_HPP

#include "Chamber.hpp"
#include <functional>

class EventChamber : public Chamber {
private:
    bool isTriggered;
    int eventID;
    std::function<void(int)> onEventTriggeredCallback;
public:
    EventChamber();
    EventChamber(int eID, std::function<void(int)> callback, int branchID);
    ~EventChamber();
    void triggerEvent();
    void visitChamber() override;
};

#endif