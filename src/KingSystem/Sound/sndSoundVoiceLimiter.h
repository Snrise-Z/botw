#pragma once

#include <aal/Handle.h>
#include <container/seadObjList.h>
#include <heap/seadHeap.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

class SoundVoiceLimiter {
public:
    SoundVoiceLimiter();
    virtual ~SoundVoiceLimiter();

private:
    /// A voice tracked by the limiter. Its list node is 0x20 bytes (an aal::Handle followed by
    /// limiter bookkeeping).
    struct VoiceHandle {
        aal::Handle handle;  // 0x00
        u8 _10[0x10];        // 0x10
    };
    static_assert(sizeof(VoiceHandle) == 0x20, "VoiceHandle size mismatch");

    struct Group {
        sead::ObjList<VoiceHandle> mActiveVoices;    // 0x00
        sead::ObjList<VoiceHandle> mStoppingVoices;  // 0x30
        s32 mCountdown = 0;                          // 0x60
    };

    bool mInitialized = false;         // 0x08
    Group mGroups[11];                 // 0x10
    sead::CriticalSection mCS;         // 0x488
    sead::Heap* mDebugHeap = nullptr;  // 0x4c8
};
KSYS_CHECK_SIZE_NX150(SoundVoiceLimiter, 0x4d0);

}  // namespace ksys::snd
