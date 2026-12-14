#include "Game/UI/uiTipsMgr.h"

#include <basis/seadNew.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <resource/seadResource.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actAiQueries.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/HeapUtil.h"

namespace uking::ui {

TipsMgr* TipsMgr::sInstance = nullptr;
TipsMgr::SingletonDisposer_* TipsMgr::SingletonDisposer_::sStaticDisposer = nullptr;

// The queries of the actor spawned by loadResourcesAndSpawnActor.
static const ksys::act::ai::Queries* sTipsSystemActorQueries = nullptr;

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
