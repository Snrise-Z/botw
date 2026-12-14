#pragma once

#include <basis/seadTypes.h>
#include <container/seadObjList.h>
#include <thread/seadCriticalSection.h>

namespace aal {

/// Queues and ages the audio library's on-screen debug messages.
class DebugMessageMgr {
public:
    void calc();

private:
    /// A single queued debug message; the list node is stored by the ObjList that owns it.
    struct Entry {
        u8 _0[0x120];  // 0x00
        f32 mTimer;    // 0x120
    };

    u8 _0[0x10];                             // 0x00
    sead::ObjList<Entry> mList;              // 0x10
    u8 _40[0x5c];                            // 0x40
    s32 mFrameCount;                         // 0x9c
    u8 _a0[0x8];                             // 0xa0
    sead::CriticalSection mCriticalSection;  // 0xa8
};

}  // namespace aal
