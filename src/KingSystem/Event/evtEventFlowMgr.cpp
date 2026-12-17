#include "KingSystem/Event/evtEventFlowMgr.h"

#include <basis/seadNew.h>
#include <new>
#include <prim/seadScopedLock.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtEventFlow.h"
#include "KingSystem/Event/evtInfoData.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace ksys::evt {

namespace {

constexpr s32 cNumEventFlows = 0x60;
constexpr s32 cNumActorSlots = 0x40;
constexpr s32 cNumEventTagSlots = 0x10;
constexpr s32 cNumEventFlowSets4 = 4;
constexpr s32 cNumEventFlowSets8 = 8;
constexpr s32 cNumEventFlowSets16 = 0x10;

}  // namespace

EventFlowMgr::EventFlowMgr(sead::Heap* heap) {
    if (auto* flows = new (heap, 8, std::nothrow) EventFlow[cNumEventFlows])
        mEventFlows = sead::Buffer<EventFlow>(cNumEventFlows, flows);

    mHeap = heap;

    if (auto* slots = new (heap, 8, std::nothrow) ActorSlot[cNumActorSlots])
        mActorSlots = sead::Buffer<ActorSlot>(cNumActorSlots, slots);

    if (auto* slots = new (heap, 8, std::nothrow) ActorSlot[cNumEventTagSlots])
        mEventTagSlots = sead::Buffer<ActorSlot>(cNumEventTagSlots, slots);

    if (auto* sets = new (heap, 8, std::nothrow) EventFlowSet[cNumEventFlowSets4])
        mEventFlowSets4 = sead::Buffer<EventFlowSet>(cNumEventFlowSets4, sets);

    if (auto* sets = new (heap, 8, std::nothrow) EventFlowSet[cNumEventFlowSets8])
        mEventFlowSets8 = sead::Buffer<EventFlowSet>(cNumEventFlowSets8, sets);

    if (auto* sets = new (heap, 8, std::nothrow) EventFlowSet[cNumEventFlowSets16])
        mEventFlowSets16 = sead::Buffer<EventFlowSet>(cNumEventFlowSets16, sets);

    mCalcCount = 0;
    mIsUpdating = false;
}

void EventFlowMgr::calc(bool force) {
    mIsUpdating = true;
    updateActorSlots();

    const s32 count = mEventFlows.size();
    if (count > 0) {
        if (force) {
            for (s32 i = 0; i < count; ++i)
                mEventFlows[i].init(true);
        } else {
            for (s32 i = 0; i < count; ++i) {
                if (i % 5 == mCalcCount % 5)
                    mEventFlows[i].init(false);
            }
        }
    }

    ++mCalcCount;
    mIsUpdating = false;
}

EventFlow* EventFlowMgr::loadSimple(const sead::SafeString& flow_name,
                                    const sead::SafeString& entry_point) {
    return load(flow_name, entry_point, false, false, nullptr);
}

// NON_MATCHING: purely codegen differences: the compiler places the name comparison block of the
// event flow search loop out of line, merges the two event flow state checks into a single
// comparison chain, and assigns the temporary event info strings to different stack slots.
EventFlow* EventFlowMgr::load(const sead::SafeString& flow_name,
                              const sead::SafeString& entry_point, bool check_mode,
                              bool is_resident, sead::Heap* heap) {
    if ((Manager::instance()->getFlags() & 0x20000) && !is_resident)
        return nullptr;

    const auto lock = sead::makeScopedLock(mCriticalSection);

    for (s32 i = 0; i < mEventFlows.size(); ++i) {
        EventFlow& flow = mEventFlows[i];
        if (flow.mState != 0 && flow.mState != 5 && flow.mIndex < 0 &&
            flow.mEntryPointName == entry_point && flow.mName == flow_name) {
            ++flow.mRefCount;
            return &flow;
        }
    }

    // Demo103_0 is loaded like any other flow; SDemo_D-6 is special-cased so that its entry
    // point string is terminated before the flow is set up. The original terminates it twice.
    if (flow_name != "Demo103_0" && flow_name == "SDemo_D-6") {
        (void)entry_point.cstr();
        (void)entry_point.cstr();
    }

    EventFlow* flow = nullptr;
    for (s32 i = 0; i < mEventFlows.size(); ++i) {
        if (mEventFlows[i].mState == 0) {
            flow = &mEventFlows[i];
            break;
        }
    }
    if (!flow)
        return nullptr;

    al::ByamlIter iter;
    if (!InfoData::instance()->getEntry(&iter, flow_name, entry_point)) {
        // Only used for debugging.
        sead::FormatFixedSafeString<96> path("EventFlow/%s.%s", flow_name.cstr(), "bfevfl");
        (void)path;
        return nullptr;
    }

    const char* movie = nullptr;
    if (iter.tryGetStringByKey(&movie, "movie"))
        return nullptr;

    if (check_mode) {
        const char* mode = nullptr;
        if (iter.tryGetStringByKey(&mode, "mode")) {
            if (sead::SafeString(mode) == "FullPackage" || sead::SafeString(mode) == "Load")
                return nullptr;
        }
    }

    if (!heap)
        heap = mHeap;

    flow->initAndAllocResource(heap, flow_name, entry_point, iter);
    if (is_resident)
        flow->mFlag = true;
    ++flow->mRefCount;
    return flow;
}

void EventFlowMgr::unload(EventFlow* flow) {
    mCriticalSection.lock();
    flow->unload(true);
    mCriticalSection.unlock();
}

EventFlow* EventFlowMgr::acquireEventFlow(const sead::SafeString& event_name,
                                          const sead::SafeString& entry_point_name) {
    mIsUpdating = true;

    for (s32 i = 0; i < mEventFlows.size(); ++i) {
        EventFlow& flow = mEventFlows[i];
        const u32 state = flow.mState;
        if (state == 3 || state == 4) {
            if (flow.mName == event_name && flow.mEntryPointName == entry_point_name) {
                mIsUpdating = false;
                if (flow.mState != 3)
                    return nullptr;
                flow.setState4();
                return &flow;
            }
        }
    }

    mIsUpdating = false;
    return nullptr;
}

bool EventFlowMgr::areAllEventFlowsReady() const {
    if (mEventFlows.size() < 1)
        return true;

    for (s32 i = 0; i < mEventFlows.size(); ++i) {
        const EventFlow& flow = mEventFlows[i];
        if (flow.mState != 3 && flow.mState != 0)
            return false;
    }

    return true;
}

EventFlowMgr::ActorSlot* EventFlowMgr::findFreeActorSlot(act::Actor* actor) {
    if (actor->getSchedule()) {
        ActorSlot* slot = nullptr;
        for (s32 i = 0; i < mActorSlots.size(); ++i) {
            if (!mActorSlots[i].mIsUsed) {
                slot = &mActorSlots[i];
                break;
            }
        }

        if (slot)
            slot->assignToActor(actor);
        return slot;
    }

    if (actor->getName() != "EventTag")
        return nullptr;

    ActorSlot* slot = nullptr;
    for (s32 i = 0; i < mEventTagSlots.size(); ++i) {
        if (!mEventTagSlots[i].mIsUsed) {
            slot = &mEventTagSlots[i];
            break;
        }
    }

    if (slot)
        slot->assignToActor(actor);
    return slot;
}

bool EventFlowMgr::loadEventResourceForAllEventFlows(bool wait) {
    bool all_loaded = true;

    for (s32 i = 0; i < mEventFlows.size(); ++i) {
        EventFlow& flow = mEventFlows[i];
        if (flow.mState != 0)
            all_loaded &= flow.loadEventResource(wait);
    }

    return all_loaded;
}

}  // namespace ksys::evt
