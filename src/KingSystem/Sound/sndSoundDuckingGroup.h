#pragma once

#include <aal/Handle.h>
#include <basis/seadTypes.h>
#include <container/seadObjList.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Sound/sndDuckingMgr.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

class SoundDuckingEntry {
public:
    /// Starts the timed ducking controlled by this entry.
    void enableTimedDuckingEntry();

private:
    s32 mId;        // 0x00
    s32 mTimer;     // 0x04
    bool mEnabled;  // 0x08
};

/// One ducking group: a small fixed-capacity list of ducking targets.
class SoundDuckingGroup {
public:
    SoundDuckingGroup() = default;
    virtual ~SoundDuckingGroup();

    bool isClaimed() const { return mClaimed; }
    void calc();

private:
    /// A target whose volume is being ducked.
    struct Target {
        aal::Handle handle;  // 0x00
        bool mActive;        // 0x10
        f32 mVolume;         // 0x14
    };
    KSYS_CHECK_SIZE_NX150(Target, 0x18);

    sead::FixedObjList<Target, 8> mTargets;  // 0x08
    DuckingMgr::Entry* mEntry{};             // 0x178
    sead::CriticalSection mCS;               // 0x180
    bool mClaimed{};                         // 0x1c0
};
KSYS_CHECK_SIZE_NX150(SoundDuckingGroup, 0x1c8);

}  // namespace ksys::snd
