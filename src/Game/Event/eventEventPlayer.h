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
    SEAD_RTTI_OVERRIDE(EventPlayer, ksys::evt::EventFlowControl)

public:
    EventPlayer(sead::Heap* heap, ksys::evt::Event* event);
    ~EventPlayer() override;

    void reset() override;
    void destroy() override;
    void start() override;
    bool calc() override;
    void updateStatus() override;
    const char* getStatusStr() override;
    void init(void* meta_data_pack, void* link) override;

protected:
    void registerEventIfNeeded();
    void unregisterEventIfNeeded();

    void setDemoIsPlayedFlag();
    void resetFadeDemoScreen();
    void closeFadeDemoScreen();
    void closeFadeScreen();
    bool isFadeDemoScreenOpened() const;
    bool isFadeScreenOpened() const;
    bool isFadeDemoScreenOpenedOrOpening() const;
    bool isFadeScreenOpenedOrOpening() const;
    bool isFadeScreenClosed() const;

private:
    static constexpr u32 Registered = 1;
    ksys::evt::Event* mEvent = nullptr;  // 0x08

    /// State of the event skip UI; 0 is idle and setSkippable sets 4 when skipping is enabled.
    u32 mSkipState = 0;  // 0x10

    /// Bit 0 records whether the event is registered with the event manager. The remaining bits
    /// are used by handleEventSkip to track the skip screen.
    u32 mFlags = 0;  // 0x14

    /// Number of frames the event flow has been waiting to become ready. EventPlayerFlowchart's
    /// setup() resets it, checkReadyToPlay appends the remaining timeout to the status string once
    /// it exceeds 450 frames and gives up on the event after 3600 frames.
    s32 mWaitFrameCount = 0;  // 0x18

    u8 _1c[0x4];  // 0x1c
};
KSYS_CHECK_SIZE_NX150(EventPlayer, 0x20);

}  // namespace uking::event
