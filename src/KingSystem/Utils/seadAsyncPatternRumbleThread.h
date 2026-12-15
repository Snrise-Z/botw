#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <thread/seadCriticalSection.h>
#include <thread/seadThread.h>

#include "KingSystem/Utils/Types.h"

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

class AsyncPatternRumbleThread : public Thread {
public:
    AsyncPatternRumbleThread(Heap* heap, s32 priority);
    ~AsyncPatternRumbleThread() override = default;

    void calc_(MessageQueue::Element msg) override;

private:
    u8 _100[0x118 - 0x100];            // 0x100
    CriticalSection mCriticalSection;  // 0x118

public:
    s64 mDuration;  // 0x158
};
KSYS_CHECK_SIZE_NX150(AsyncPatternRumbleThread, 0x160);

}  // namespace sead
