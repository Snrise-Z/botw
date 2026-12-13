#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Event/evtEventFlowControl.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::evt {
class Event;
}

namespace uking::event {

/// Implements the event flow logic of an event that was started by the event system.
class EventPlayer : public ksys::evt::EventFlowControl {
public:
    EventPlayer(sead::Heap* heap, ksys::evt::Event* event);
    ~EventPlayer() override;

    void m2() override;
    void destroy() override;
    void m4() override;
    bool calc() override;
    void m6() override;
    void m7() override;
    void init(void* arg1, void* arg2) override;

    virtual void updateStatus();
    virtual const char* getStatusStr();

private:
    ksys::evt::Event* mEvent = nullptr;  // 0x08
    u8 _10[0x10];                        // 0x10
};
KSYS_CHECK_SIZE_NX150(EventPlayer, 0x20);

/// Plays a movie as part of an event.
class EventPlayerMovie : public EventPlayer {
public:
    EventPlayerMovie(sead::Heap* heap, ksys::evt::Event* event);
    ~EventPlayerMovie() override;

private:
    u8 _20[0x1c8 - 0x20];
};
KSYS_CHECK_SIZE_NX150(EventPlayerMovie, 0x1c8);

/// Runs an event flow chart.
class EventPlayerFlowchart : public EventPlayer {
public:
    EventPlayerFlowchart(sead::Heap* heap, ksys::evt::Event* event);
    ~EventPlayerFlowchart() override;

private:
    u8 _20[0x3e0 - 0x20];
};
KSYS_CHECK_SIZE_NX150(EventPlayerFlowchart, 0x3e0);

}  // namespace uking::event
