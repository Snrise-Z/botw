#pragma once

#include <basis/seadTypes.h>
#include <controller/seadController.h>
#include <controller/seadControllerAddon.h>
#include <controller/seadControllerMgr.h>
#include <heap/seadHeap.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadThread.h>

#include "KingSystem/Utils/Types.h"

// Declarations for sead types that are used by the game but are missing from the pinned sead
// submodule. Keep them here until sead gains them upstream.

namespace sead {

class AsyncPatternRumbleThread : public Thread {
public:
    AsyncPatternRumbleThread(Heap* heap, s32 priority);
    ~AsyncPatternRumbleThread() override;

    void calc_(MessageQueue::Element msg) override;

private:
    u8 _100[0x158 - 0x100];  // 0x100

public:
    s64 mDuration;  // 0x158
};
KSYS_CHECK_SIZE_NX150(AsyncPatternRumbleThread, 0x160);

class NinJoyNpadController : public Controller {
    SEAD_RTTI_OVERRIDE(NinJoyNpadController, Controller)

public:
    NinJoyNpadController(ControllerMgr* mgr, s32 port);
    ~NinJoyNpadController() override;

    void calcImpl_() override;

private:
    u8 _178[0x188 - 0x178];  // 0x178
};
KSYS_CHECK_SIZE_NX150(NinJoyNpadController, 0x188);

class NinSixAxisSensorAddon : public ControllerAddon {
    SEAD_RTTI_OVERRIDE(NinSixAxisSensorAddon, ControllerAddon)

public:
    NinSixAxisSensorAddon(Controller* controller, bool is_left);
    ~NinSixAxisSensorAddon() override;

    bool calc() override;

private:
    u8 _28[0x4b8 - 0x28];  // 0x28
};
KSYS_CHECK_SIZE_NX150(NinSixAxisSensorAddon, 0x4b8);

}  // namespace sead
