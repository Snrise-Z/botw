#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <thread/seadThread.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class HavokAI;

/// Partial definition. Only the members used by decompiled code so far are modelled.
class NavMeshSystemThread : public sead::Thread {
public:
    NavMeshSystemThread(HavokAI* havokAI, sead::Heap* heap);

    void sendStepMessage(f32 dt);

protected:
    void calc_(sead::MessageQueue::Element msg) override;

private:
    HavokAI* mHavokAI;  // 0x100
    f32 mStepTime;      // 0x108
    bool mPaused;       // 0x10c
};
KSYS_CHECK_SIZE_NX150(NavMeshSystemThread, 0x110);

}  // namespace ksys::phys
