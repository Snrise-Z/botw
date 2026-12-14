#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include <thread/seadThread.h>

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

// Manager for the Sheikah Sensor / radar search.
class RadarMgr {
    RadarMgr() = default;
    SEAD_SINGLETON_DISPOSER(RadarMgr)

public:
    virtual ~RadarMgr();

    void threadFn(sead::Thread* thread, s32 cmd);
    bool invoked2(s32 cmd);
    void invoked3(s32 a, s32 b);

    /// Returns whether the radar search is currently paused.
    bool isPaused() const;

    /// Returns whether a radar search target name is currently set.
    bool hasSearchTarget() const { return mHasSearchTarget; }

private:
    // TODO: most members have not been named yet.
    u64 _28 = 0;
    sead::Delegate2<RadarMgr, sead::Thread*, s32> mThreadDelegate{this, &RadarMgr::threadFn};
    bool _50 = true;
    bool _51 = false;
    u8 _52;
    u8 _53 = 0xff;
    u8 _54 = 0xff;
    bool _55 = true;
    u16 _56[2] = {};
    /// Set once a radar search target name has been assigned; cleared when it is consumed.
    bool mHasSearchTarget = false;
    u8 _5b;
    u32 _5c = 0;
    u64 _60 = 0;
    u64 _68 = 0;
    u64 _70 = 0;
    u64 _78 = 0;
    f32 _80 = 1.0f;
    f32 _84 = 0.0f;
    f32 _88 = 0.0f;
    f32 _8c = 1.0f;
    f32 _90 = 0.0f;
    f32 _94 = 0.0f;
    f32 _98 = 0.0f;
    f32 _9c = -1.0f;
    u64 _a0 = 0;
    u64 _a8 = 0;
    u64 _b0 = 0;
    u64 _b8 = 0;
    ksys::act::BaseProcLink mTargetProc;  // 0xc0
    u64 _d0 = 0;
    u64 _d8 = 0;
    u64 _e0 = 0;
    u64 _e8 = 0;
    u64 _f0 = 0;
    u64 _f8 = 0;
    u32 _100 = 0;
    u32 _104;
    sead::FixedSafeString<64> _108;
    sead::FixedSafeString<64> _160;
    u32 _1b8 = 0;
    u32 _1bc = 0;
    sead::Delegate1R<RadarMgr, s32, bool> mInvoked2Delegate{this, &RadarMgr::invoked2};
    sead::Delegate2<RadarMgr, s32, s32> mInvoked3Delegate{this, &RadarMgr::invoked3};
};
KSYS_CHECK_SIZE_NX150(RadarMgr, 0x200);

}  // namespace uking
