#pragma once

#include <basis/seadTypes.h>
#include <container/seadObjArray.h>
#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
}

namespace ksys::act::ai {
class Queries;
}

namespace uking::ui {

class TipsMgr {
    SEAD_SINGLETON_DISPOSER(TipsMgr)

public:
    void init(sead::Heap* heap);

    void loadResourcesAndSpawnActor();

private:
    static constexpr s32 cNumGroups = 9;
    static constexpr s32 cMaxCollectedTips = 1000;

    enum class Interval {
        UntilPowerOff = 0,
        None = 1,
        UntilPassGameClock = 2,
        UntilPassRealClock = 3,
        UntilReadOtherTips = 4,
    };

    // Priority of a tip. The values match the "Priority_0".."Priority_4" resource strings;
    // 0 is the highest priority (such tips are offered first).
    enum class Priority {
        Highest = 0,
        High = 1,
        Normal = 2,
        Low = 3,
        Lowest = 4,
    };

    struct Tip {
        sead::SafeString mConditionEntry;
        sead::SafeString mConditionFile;
        sead::SafeString mMessageId;
        Interval mInterval = Interval::UntilPowerOff;
        s32 mIntervalOption;
        Priority mPriority = Priority::Highest;
        u32 _3c;
        s32 mLastShownReadCount;
        s32 mLastShownHour;
        s32 mShownCount;
        u64 mLastShownTime;
        s32 mIndex = 0;
    };
    KSYS_CHECK_SIZE_NX150(Tip, 0x60);

    struct EventFlowEntry {
        sead::SafeString mComment;
        sead::SafeString mEntry;
        sead::SafeString mEvfl;
    };
    KSYS_CHECK_SIZE_NX150(EventFlowEntry, 0x30);

    sead::Heap* mHeap = nullptr;                    // 0x20
    u8 _28[8];                                      // 0x28
    sead::ObjArray<Tip> mTipGroups[cNumGroups];     // 0x30
    sead::PtrArray<Tip> mCollectedTips;             // 0x150
    Tip* mCollectedTipsBuffer[cMaxCollectedTips];   // 0x160
    s32 mShownTipCount = 0;                         // 0x20a0
    ksys::res::Handle mCommonEvflHandle;            // 0x20a8
    ksys::res::Handle mEvflHandles[cNumGroups];     // 0x20f8
    ksys::act::Actor* mTipsActor = nullptr;         // 0x23c8
    ksys::res::Handle mTipFileHandles[cNumGroups];  // 0x23d0
    ksys::res::Handle mDebugEventFlowEntryHandle;   // 0x26a0
    EventFlowEntry* mEventFlowEntries = nullptr;    // 0x26f0
    s32 mEventFlowEntryCount = 0;                   // 0x26f8
    bool mAwake = false;                            // 0x26fc
};
KSYS_CHECK_SIZE_NX150(TipsMgr, 0x2700);

}  // namespace uking::ui
