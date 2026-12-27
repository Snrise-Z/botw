#include "KingSystem/Event/evtContext.h"

#include <basis/seadNew.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/Event/evtActorFactory.h"
#include "KingSystem/Event/evtActorManager.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtEventFlow.h"
#include "KingSystem/Event/evtEventFlowMgr.h"
#include "KingSystem/Event/evtInfoData.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtMovieDemoStateBase.h"
namespace ksys::evt {

// NON_MATCHING: the compiler initialises the members with default initialisers in a different
// order, passes the address of a stack temporary as the reusable event argument and allocates a few
// registers differently; the logic is identical.
Context::Context(sead::Heap* heap, const BaseProcLinkForEvent& base) : mHeap(heap) {
    mBaseProcLinkForEvent.assign(base);
    mState = 0;

    const s32 flags = base.getMetadata().getFlags().getDirect();
    if (flags <= 0x1f3) {
        act::ActorSystem::instance()->getEventFlags() |= 1;
        mIsNotEachFrame = true;
    } else {
        mIsNotEachFrame = false;
    }

    act::Actor* actor = mBaseProcLinkForEvent.acquireActor();
    if (actor) {
        mHasActor = true;
        mTransform = actor->getMtx();
    } else {
        mHasActor = false;
    }

    mMovieDemoState = Manager::instance()->getActorFactory()->makeMovieDemoState(heap);

    Event::InitArg arg;
    arg.mHeap = heap;
    arg.mContext = this;
    arg.mEventName = base.getMetadata().getEventName().cstr();
    arg.mEntryPointName = base.getMetadata().getEntryPointName().cstr();
    arg.mMode = 0;
    arg.mModeOverride = flags != 0x1f4 ? 4 : 3;

    Event* event = nullptr;
    al::ByamlIter iter;
    if (!InfoData::instance()->getEntry(&iter, base.getMetadata().getEventName(),
                                        base.getMetadata().getEntryPointName())) {
        mEvents.allocBuffer(1, heap, 8);
        event = makeEventFlowByName(
            reinterpret_cast<Event*>(const_cast<BaseProcLinkForEvent*>(&base)), heap,
            base.getMetadata().getEventName(), base.getMetadata().getEntryPointName(), arg);
        mEvents.pushBack(event);
    } else {
        al::ByamlIter child_iter;
        s32 num_children = 0;
        if (!base.getMetadata().isForceNoChild() && iter.tryGetIterByKey(&child_iter, "child"))
            num_children = child_iter.getSize();

        mEvents.allocBuffer(num_children + 1, heap, 8);
        event = makeEventFlow(reinterpret_cast<Event*>(const_cast<BaseProcLinkForEvent*>(&base)),
                              heap, &iter, arg);
        mEvents.pushBack(event);

        if (num_children > 0)
            mChildEventFlows.tryAllocBuffer(num_children, heap, 8);

        for (s32 i = 0; i < child_iter.getSize(); ++i) {
            al::ByamlIter entry_iter;
            if (!child_iter.tryGetIterByIndex(&entry_iter, i))
                continue;

            const char* file;
            const char* entry_point;
            if (!entry_iter.tryGetStringByKey(&file, "file") ||
                !entry_iter.tryGetStringByKey(&entry_point, "entry"))
                continue;

            event = makeEventFlowByName(
                reinterpret_cast<Event*>(const_cast<BaseProcLinkForEvent*>(&base)), heap,
                sead::SafeString(file), sead::SafeString(entry_point), arg);
            mEvents.pushBack(event);
        }
    }

    mCurrentEventIndex = 0;
    mEventIndices[0] = 0;
    mEvents[0]->initEventAndReport(true);

    mPausesNonDemoMembers = false;
    for (s32 i = 0; i < mEvents.size(); ++i) {
        if (mEvents[i]->byte3FlagIsSet())
            mPausesNonDemoMembers = true;
    }

    mLastPlayerDir = sead::Vector2f::zero;
    mLastPlayerPos = sead::Vector2f::zero;
}

// NON_MATCHING: the compiler allocates the child event flow pointer and the current event index to
// different registers and compares the latter as a 64-bit value; the logic is identical.
void Context::loadChildrenEvents() {
    if (!mChildEventFlows.isBufferReady())
        return;

    for (s32 i = 1; i <= mChildEventFlows.size(); ++i) {
        ChildEventFlow& child = mChildEventFlows[i - 1];
        if (child.flow)
            continue;

        if (i == getCurrentEventIndex()) {
            child.loaded = true;
            continue;
        }

        if (child.loaded)
            continue;

        Event* event = mEvents.at(i);
        if (event->hasFlag(Event::Flag::HasMovie))
            continue;

        child.flow = Manager::instance()->getEventFlowMgr()->loadSimple(event->getEventName(),
                                                                        event->getEntryPointName());
    }
}

bool Context::calc() {
    if (!act::ActorSystem::instance()->getPlayer()) {
        if (sead::SafeString(mBaseProcLinkForEvent.getMetadata().getEventName().cstr()) !=
            "Demo169_0") {
            sead::FixedSafeString<128> flow_path;
            flow_path.format("%s.bfevfl",
                             mBaseProcLinkForEvent.getMetadata().getEventName().cstr());
            return true;
        }
    }

    const bool result = getCurrentEvent()->calc();
    mEventEnded = false;
    ++mFrame;
    if (!result)
        return false;

    if (Manager::instance()->mActiveEventFlowName == getCurrentEvent()->getEventName()) {
        getCurrentEvent()->x(true);
        mEventActive = true;
    } else {
        sead::SafeString flow_name = getCurrentEvent()->mMoviePath;
        if (!flow_name.isEmpty()) {
            s32 index;
            bool found = false;
            if (!(getCurrentEvent()->getFlagsDirect() & 0x100000)) {
                index = findEventIndex(sead::SafeString(flow_name), sead::SafeString(flow_name));
                found = true;
            } else {
                while (!flow_name.isEmpty()) {
                    index = findEventIndex(sead::SafeString(flow_name.cstr()),
                                           sead::SafeString(flow_name.cstr()));
                    Event* event = mEvents.at(index);
                    if (!(event->getFlagsDirect() & 0x100000)) {
                        found = true;
                        break;
                    }
                    flow_name = event->mMoviePath;
                }
            }

            if (found) {
                const u64 current_flags = getCurrentEventUnchecked()->getFlagsDirect();
                if ((current_flags & 0x60) == 0) {
                    const s32 slot =
                        static_cast<u32>(mCurrentEventIndex) < 8 ? mCurrentEventIndex : 0;
                    mEventIndices[slot] = static_cast<s8>(index);

                    Event* next_event = getCurrentEventUnchecked();
                    next_event->setFlagsDirect(
                        (current_flags & 0x8000000000) ?
                            (next_event->getFlagsDirect() | 0x8000000000) :
                            (next_event->getFlagsDirect() & ~u64(0x8000000000)));

                    next_event = getCurrentEventUnchecked();
                    next_event->setFlagsDirect(
                        (current_flags & 0x4000000000) ?
                            (next_event->getFlagsDirect() | 0x4000000000) :
                            (next_event->getFlagsDirect() & ~u64(0x4000000000)));

                    getCurrentEvent()->initEventAndReport(false);
                    mEventEnded = true;
                    return false;
                }
            }
        }
    }

    if (mCurrentEventIndex == 0)
        return true;

    Event* prev_event = mEvents.at(getCurrentEventIndex());
    --mCurrentEventIndex;

    if (prev_event->getFlagsDirect() & 0x20)
        getCurrentEvent()->x(false);
    if (prev_event->getFlagsDirect() & 0x40)
        getCurrentEvent()->exitEventMaybe();

    sCurrentEvent = getCurrentEvent();
    getCurrentEvent()->updateAwareness(prev_event);

    evfl::ActionDoneHandler& handler = getCurrentEventUnchecked()->mActionDoneHandler1;
    if (handler.IsFlowchart()) {
        if (handler.GetFlowchartContext() && handler.GetNodeIdx() >= 0 &&
            handler.GetFlowchartObj() && !handler.IsHandled()) {
            handler.MarkHandled();
            handler.InvokeFromFlowchartImpl();
        }
    } else {
        if (handler.GetFlowchartObj() && !handler.IsHandled()) {
            handler.MarkHandled();
            handler.InvokeFromTimelineImpl();
        }
    }

    sCurrentEvent = nullptr;
    mEventEnded = true;
    return false;
}

void Context::updateEventsStatus() {
    getCurrentEvent()->updateStatus();
}

void Context::setFlag4() {
    getCurrentEvent()->setFlag4();
}

void Context::setActorBeingDeleted() {
    mActorBeingDeleted = true;
}

Actor* Context::getActorByPointer(act::BaseProc* proc) const {
    ActorManager* manager = getCurrentEventUnchecked()->getActorManager();
    if (!manager)
        return nullptr;

    return manager->getActorByPointer(proc);
}

Actor* Context::getActorByName(const sead::SafeString& name,
                               const sead::SafeString& sub_name) const {
    const ActorManager* manager = getCurrentEventUnchecked()->getActorManager();
    if (!manager)
        return nullptr;

    Actor* actor = manager->getActorByName(name, sub_name);
    if (actor)
        return actor;

    if (!sub_name.isEmpty())
        return nullptr;

    return manager->getActorByName(name, "0");
}

s32 Context::findEventIndex(const sead::SafeString& flow_name,
                            const sead::SafeString& entry_point) {
    for (s32 i = 0; i < mEvents.size(); ++i) {
        if (mEvents[i]->getEventName() == flow_name &&
            mEvents[i]->getEntryPointName() == entry_point)
            return i;
    }
    return -1;
}

sead::SafeString Context::getEventName() const {
    return getCurrentEvent()->getEventName();
}

sead::SafeString Context::getEntryPointName() const {
    return getCurrentEvent()->getEntryPointName();
}

void Context::setNoDeleteCurrentActor(bool no_delete) {
    ActorManager* manager = getCurrentEventUnchecked()->getActorManager();
    if (manager)
        manager->setNoDeleteCurrentActor(no_delete);
}

// NON_MATCHING: the inlined EventFlow library moves the intrusive list node with insert-front
// instead of the splice used by our copy of the library; the remaining difference is register
// allocation. The logic is identical.
void Context::callDemoFromEventFlow(const sead::SafeString& flow_name,
                                    const sead::SafeString& entry_point, s32 mode,
                                    evfl::ActionDoneHandler* handler) {
    if (Manager::instance()->mActiveEventFlowName == getCurrentEvent()->getEventName()) {
        getCurrentEvent()->x(true);
        mEventActive = true;
        handler->Reset();
        return;
    }

    const s32 index =
        findEventIndex(sead::SafeString(flow_name.cstr()), sead::SafeString(entry_point.cstr()));

    Event* event = getCurrentEvent();
    event->mActionDoneHandler1 = std::move(*handler);

    mCurrentEventIndex += 1;
    const s32 slot = static_cast<u32>(mCurrentEventIndex) < 8 ? mCurrentEventIndex : 0;
    mEventIndices[slot] = index;

    event = getCurrentEventUnchecked();
    if (mode == 1)
        event->setFlagsDirect(event->getFlagsDirect() | 0x8000000000);
    else if (mode == 2)
        event->setFlagsDirect(event->getFlagsDirect() | 0x4000000000);

    event->initEventAndReport(false);
    mEventEnded = true;
}

Context::~Context() {
    for (s32 i = 0; i < mEvents.size(); ++i) {
        Event* event = mEvents[i];
        if ((event->getFlagsDirect() & 0x20000040000) == 0x20000040000) {
            Manager::instance()->mEventEnded = true;
            break;
        }
    }

    for (s32 i = 0; i < mEvents.size(); ++i) {
        Event* event = mEvents[i];
        if (event)
            delete event;
    }
    mEvents.freeBuffer();

    if (mMovieDemoState)
        delete mMovieDemoState;

    if (mChildEventFlows.isBufferReady()) {
        for (s32 i = 0; i < mChildEventFlows.size(); ++i) {
            ChildEventFlow& child = mChildEventFlows[i];
            if (child.flow)
                child.flow->unload(true);
        }
        mChildEventFlows.freeBuffer();
    }

    unloadEventFlows(Manager::instance());

    if (mIsNotEachFrame)
        act::ActorSystem::instance()->getEventFlags() &= ~1;
}

}  // namespace ksys::evt
