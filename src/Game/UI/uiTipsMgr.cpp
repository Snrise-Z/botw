#include "Game/UI/uiTipsMgr.h"

#include <basis/seadNew.h>
#include <framework/seadHeapPolicies.h>
#include <heap/seadHeap.h>
#include <prim/seadEnum.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <resource/seadResource.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actAiQueries.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Resource/resResourceMgrTask.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/HeapUtil.h"
#include "KingSystem/Volante/vltCameraMgrTask.h"
#include "KingSystem/Volante/vltLayerMgrTask.h"

namespace uking::ui {

TipsMgr* TipsMgr::sInstance = nullptr;
TipsMgr::SingletonDisposer_* TipsMgr::SingletonDisposer_::sStaticDisposer = nullptr;

// The queries of the actor spawned by loadResourcesAndSpawnActor.
static const ksys::act::ai::Queries* sTipsSystemActorQueries = nullptr;

// Whether this is the first time tips are being loaded. Mirrors the "FirstTips" game data flag.
KSYS_VISIBILITY_HIDDEN bool sIsFirstTips = false;

void setIsFirstTipsToFalse() {
    sIsFirstTips = false;
}

KSYS_ALWAYS_INLINE static const char* getTipsGroupName(s32 index) {
    if (static_cast<u32>(index) >= 9)
        return nullptr;
    static char** spTextPtr = nullptr;
    if (spTextPtr)
        return spTextPtr[index];

    sead::ScopedLock<sead::CriticalSection> lock(sead::EnumUtil::getParseTextCS_());
    if (!spTextPtr) {
        static char* sTextPtr[9];
        static sead::FixedSafeString<100> sTextAll =
            sead::SafeString("TipsWorld,TipsPlayer,TipsItem,TipsEnemy,TipsField,TipsDungeon,"
                             "TipsChallenge,TipsGameOver,TipsNotify");
        sead::EnumUtil::parseText_(sTextPtr, sTextAll.getBuffer(), 9);
        spTextPtr = sTextPtr;
    }

    return spTextPtr[index];
}

// NON_MATCHING: the cached table pointer is addressed directly instead of through a global offset
// table entry and the already-built fast path is laid out as its own block, so the function is 12
// bytes smaller. The table, the lazily parsed string, the lock and every branch are identical.
const char* getTipString(u32 index) {
    return getTipsGroupName(index);
}

void* tipsEvflAllocFromHeap(size_t size, size_t alignment, void* userdata) {
    return static_cast<sead::Heap*>(userdata)->tryAlloc(size, alignment);
}

void tipsEvflFreeToHeap(void* ptr, void* userdata) {
    static_cast<sead::Heap*>(userdata)->free(ptr);
}

// The tips action handlers all end by running the same "action completed" logic.
void handler_TipsDisplayOK(const evfl::ActionArg& arg, evfl::ActionDoneHandler done) {
    if (arg.actor_user_data)
        *static_cast<bool*>(arg.actor_user_data) = true;

    if (done.IsFlowchart()) {
        if (done.GetFlowchartContext() && done.GetNodeIdx() >= 0 && done.GetFlowchartObj() &&
            !done.IsHandled()) {
            done.MarkHandled();
            done.InvokeFromFlowchartImpl();
        }
    } else {
        if (done.GetFlowchartObj() && !done.IsHandled()) {
            done.MarkHandled();
            done.InvokeFromTimelineImpl();
        }
    }
}

void handler_TipsDisplayNG(const evfl::ActionArg& arg, evfl::ActionDoneHandler done) {
    if (arg.actor_user_data)
        *static_cast<bool*>(arg.actor_user_data) = false;

    if (done.IsFlowchart()) {
        if (done.GetFlowchartContext() && done.GetNodeIdx() >= 0 && done.GetFlowchartObj() &&
            !done.IsHandled()) {
            done.MarkHandled();
            done.InvokeFromFlowchartImpl();
        }
    } else {
        if (done.GetFlowchartObj() && !done.IsHandled()) {
            done.MarkHandled();
            done.InvokeFromTimelineImpl();
        }
    }
}

void handler_FlagOn(const evfl::ActionArg& arg, evfl::ActionDoneHandler done) {
    ore::StringView flag_name;
    arg.param_accessor.FindString(&flag_name, "FlagName");
    if (auto* mgr = ksys::gdt::Manager::instance())
        mgr->setBoolNoCheck(true, flag_name.data());

    if (done.IsFlowchart()) {
        if (done.GetFlowchartContext() && done.GetNodeIdx() >= 0 && done.GetFlowchartObj() &&
            !done.IsHandled()) {
            done.MarkHandled();
            done.InvokeFromFlowchartImpl();
        }
    } else {
        if (done.GetFlowchartObj() && !done.IsHandled()) {
            done.MarkHandled();
            done.InvokeFromTimelineImpl();
        }
    }
}

void handler_UnknownTipsAction(const evfl::ActionArg& arg, evfl::ActionDoneHandler done) {
    if (done.IsFlowchart()) {
        if (done.GetFlowchartContext() && done.GetNodeIdx() >= 0 && done.GetFlowchartObj() &&
            !done.IsHandled()) {
            done.MarkHandled();
            done.InvokeFromFlowchartImpl();
        }
    } else {
        if (done.GetFlowchartObj() && !done.IsHandled()) {
            done.MarkHandled();
            done.InvokeFromTimelineImpl();
        }
    }
}

sead::TaskBase* createMgrTaskByName(const char* name, const sead::TaskConstructArg& arg) {
    const sead::SafeString name_str(name);
    sead::Heap* heap = arg.heap_array->getPrimaryHeap();

    if (name_str == "CameraMgrTask")
        return new (heap) ksys::vlt::CameraMgrTask(arg);
    if (name_str == "ResourceMgrTask")
        return new (heap) ksys::res::ResourceMgrTask(arg);
    if (name_str == "LayerMgrTask")
        return new (heap) ksys::vlt::LayerMgrTask(arg);

    return nullptr;
}

// NON_MATCHING: register allocation and stack frame layout differ (the original spills `this` to
// the stack and reloads it, and the generated string-comparison loops are scheduled differently).
// The logic, the byaml keys and every field offset are identical; the size is within 2% of the
// original.
void TipsMgr::loadResourcesAndSpawnActor() {
    for (auto& handle : mTipFileHandles) {
        if (handle.isReadyOrNeedsParse())
            handle.parseResource(nullptr);
    }

    mCommonEvflHandle.parseResource(nullptr);

    for (auto& handle : mEvflHandles) {
        if (handle.isReadyOrNeedsParse())
            handle.parseResource(nullptr);
    }

    if (ksys::util::getDebugHeap()) {
        mDebugEventFlowEntryHandle.parseResource(nullptr);

        auto* heap = ksys::util::getDebugHeap();
        auto* res =
            sead::DynamicCast<sead::DirectResource>(mDebugEventFlowEntryHandle.getResource());
        al::ByamlIter iter(res->getRawData());
        const s32 count = iter.getSize();
        mEventFlowEntries = new (heap) EventFlowEntry[count];
        if (count >= 1) {
            for (s32 i = 0; i < count; ++i) {
                al::ByamlIter entry_iter;
                if (!iter.tryGetIterByIndex(&entry_iter, i))
                    continue;

                const char* value = "";
                entry_iter.tryGetStringByKey(&value, "Comment");
                mEventFlowEntries[i].mComment = value;
                value = "";
                entry_iter.tryGetStringByKey(&value, "Entry");
                mEventFlowEntries[i].mEntry = value;
                value = "";
                entry_iter.tryGetStringByKey(&value, "Evfl");
                mEventFlowEntries[i].mEvfl = value;
            }
        }
        mEventFlowEntryCount = count;
    }

    for (s32 i = 0; i < cNumGroups; ++i) {
        auto& handle = mTipFileHandles[i];
        if (!handle.hasParsedResource())
            continue;

        auto* res = sead::DynamicCast<sead::DirectResource>(handle.getResource());
        al::ByamlIter iter(res->getRawData());
        const s32 count = iter.getSize();
        if (count < 1)
            continue;

        auto& group = mTipGroups[i];
        group.tryAllocBuffer(count, mHeap);

        for (s32 j = 0; j < count; ++j) {
            al::ByamlIter entry_iter;
            if (!iter.tryGetIterByIndex(&entry_iter, j))
                continue;

            auto* tip = group.emplaceBack();

            const char* value = "";
            entry_iter.tryGetStringByKey(&value, "ConditionEntry");
            tip->mConditionEntry = value;
            value = "";
            entry_iter.tryGetStringByKey(&value, "ConditionFile");
            tip->mConditionFile = value;

            tip->mInterval = Interval::None;
            value = "";
            entry_iter.tryGetStringByKey(&value, "Interval");
            if (sead::SafeString(value) == "None")
                tip->mInterval = Interval::None;
            else if (sead::SafeString(value) == "UntillPowerOff")
                tip->mInterval = Interval::UntilPowerOff;
            else if (sead::SafeString(value) == "UntillPassRealClock")
                tip->mInterval = Interval::UntilPassRealClock;
            else if (sead::SafeString(value) == "UntillPassGameClock")
                tip->mInterval = Interval::UntilPassGameClock;
            else if (sead::SafeString(value) == "UntillReadOtherTips")
                tip->mInterval = Interval::UntilReadOtherTips;

            entry_iter.tryGetIntByKey(&tip->mIntervalOption, "IntervalOption");

            value = "";
            entry_iter.tryGetStringByKey(&value, "MessageId");
            tip->mMessageId = value;

            tip->mPriority = Priority::Normal;
            value = "";
            entry_iter.tryGetStringByKey(&value, "Priority");
            if (sead::SafeString(value) == "Priority_4")
                tip->mPriority = Priority::Lowest;
            else if (sead::SafeString(value) == "Priority_3")
                tip->mPriority = Priority::Low;
            else if (sead::SafeString(value) == "Priority_2")
                tip->mPriority = Priority::Normal;
            else if (sead::SafeString(value) == "Priority_1")
                tip->mPriority = Priority::High;
            else if (sead::SafeString(value) == "Priority_0")
                tip->mPriority = Priority::Highest;

            tip->mIndex = i;
            tip->mShownCount = 0;
            tip->mLastShownReadCount = -1;
            tip->mLastShownHour = -1;
            tip->mLastShownTime = 0;
        }
    }

    ksys::act::InstParamPack inst_params;
    inst_params->addSystemBits();

    auto* actor = ksys::act::ActorCreator::instance()->createActor("TipsSystemActor", mHeap,
                                                                   &inst_params, false, false);
    mTipsActor = actor;
    sTipsSystemActorQueries = &actor->getRootAi()->getQueries();
    mShownTipCount = 0;
}

}  // namespace uking::ui
