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
    /// A voice tracked by the limiter: a sound handle plus limiter bookkeeping. The list node for
    /// one voice is 0x20 bytes.
    struct VoiceHandle {
        aal::Handle handle;  // 0x00
        f32 mPriority;       // 0x10
        s32 mReleaseCount;   // 0x14
        s32 mTimer;          // 0x18
        u32 _1c;             // 0x1c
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
