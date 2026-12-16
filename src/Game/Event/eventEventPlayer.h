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

class EventPlayer;

/// Closes the fade screen that is used for the event demo and clears the fade status.
void closeFadeAndFadeStatus();

/// Enables or disables the screen auto-dim while an event is running.
/// The first argument is not used but occupies the leading argument slot.
void setAutoDimEnabled(EventPlayer* player, bool enabled);

/// Implements the event flow logic of an event that was started by the event system.
class EventPlayer : public ksys::evt::EventFlowControl {
public:
    EventPlayer(sead::Heap* heap, ksys::evt::Event* event);
    ~EventPlayer() override;

    void m2() override;
    void destroy() override;
    void start() override;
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

}  // namespace uking::event
