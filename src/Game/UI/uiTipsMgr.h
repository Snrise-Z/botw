#pragma once

#include <basis/seadTypes.h>
#include <container/seadObjArray.h>
#include <container/seadPtrArray.h>
#include <evfl/Action.h>
#include <evfl/Query.h>
#include <framework/seadTaskID.h>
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

/// The group name of the tip with the given index, or null if the index is out of range.
const char* getTipString(u32 index);

/// Clears the flag that keeps the game from showing a tip the first time it is loaded.
void setIsFirstTipsToFalse();

/// Allocates EventFlow memory from @a userdata (a sead::Heap).
void* tipsEvflAllocFromHeap(size_t size, size_t alignment, void* userdata);
/// Releases EventFlow memory allocated by tipsEvflAllocFromHeap().
void tipsEvflFreeToHeap(void* ptr, void* userdata);

void handler_TipsDisplayOK(const evfl::ActionArg& arg, evfl::ActionDoneHandler done);
void handler_TipsDisplayNG(const evfl::ActionArg& arg, evfl::ActionDoneHandler done);
void handler_FlagOn(const evfl::ActionArg& arg, evfl::ActionDoneHandler done);
void handler_UnknownTipsAction(const evfl::ActionArg& arg, evfl::ActionDoneHandler done);

/// Runs the AI query bound to the query user data of @a arg and returns its result.
/// The body (0x71009212d0) has not been decompiled yet; only its signature is known.
int handler_TipsQuery(const evfl::QueryArg& arg);
/// Fallback query handler for tips flows; always returns 0.
/// The body (0x7100921324) has not been decompiled yet; only its signature is known.
int handler_UnknownTipsQuery(const evfl::QueryArg& arg);

/// Creates one of the manager tasks that the game requests by name.
sead::TaskBase* createMgrTaskByName(const char* name, const sead::TaskConstructArg& arg);

class TipsMgr {
    SEAD_SINGLETON_DISPOSER(TipsMgr)

public:
    void init(sead::Heap* heap);

    void loadResourcesAndSpawnActor();

    /// Stops the tips actor and marks the manager as no longer awake.
    void sleepTipsActorAndReset();
    /// Wakes the tips actor up and marks the manager as awake.
    void initBeforeStageGen();

    /// Records the tips that the tips screen has shown since the last reset.
    void recordShownTipsMaybe();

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

    /// Returns the index of the tip group that @a index refers to, or the first group's index if
    /// it is out of range.
    static s32 getTipGroupIndex(s32 index) {
        return static_cast<u32>(index) < static_cast<u32>(cNumGroups) ? index : 0;
    }

    /// Adds the tips of the given group that can be shown to @a out.
    void collectTipsFromGroup(sead::PtrArray<Tip>* out, s32 group_index) {
        const s32 num = mTipGroups[getTipGroupIndex(group_index)].size();
        if (num < 1)
            return;

        for (s32 i = 0; i < num; ++i) {
            auto* tip = mTipGroups[getTipGroupIndex(group_index)][i];
            if (buildEventFlow(tip))
                out->pushBack(tip);
        }
    }
    /// Adds the tips that should be offered in the current situation to @a out. @a mode selects
    /// the tips of the field or dungeon group.
    void collectTipsForStage(sead::PtrArray<Tip>* out, s32 mode);
    /// Checks whether @a tip's cooldown has elapsed, builds @a tip's EventFlow from its condition
    /// file and entry point, installs the tips action and query handlers and starts the flow.
    /// Returns whether the flow's display action allows the tip to be shown; the action handlers
    /// record that decision in the returned flag.
    bool buildEventFlow(Tip* tip);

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
