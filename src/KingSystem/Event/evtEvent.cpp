#include "KingSystem/Event/evtEvent.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/Awareness/actAwareness.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/Event/evtActorManager.h"
#include "KingSystem/Event/evtContext.h"
#include "KingSystem/Event/evtEventFlow.h"
#include "KingSystem/Event/evtEventFlowBase.h"
#include "KingSystem/Event/evtEventFlowMgr.h"
#include "KingSystem/Event/evtEventResource.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/System/PlayReportMgr.h"

namespace ksys::evt {

/// The event that is currently being calculated or reported.
Event* sCurrentEvent;

// NON_MATCHING: the compiler orders the member destructor and the intrusive list updates
// differently from the original; the logic is otherwise identical.
Event::~Event() {
    sCurrentEvent = this;

    if (!mFlags.isOn(Flag::_2)) {
        if (mResource && (mResource->_1e1 & 0x8) == 0)
            delete mResource;
    }

    if (!mFlags.isOn(Flag::_1)) {
        if (mActorManager)
            delete mActorManager;
    }

    if (mFlowBase)
        mFlowBase->destroy();

    if (_120)
        operator delete[](_120);

    sCurrentEvent = nullptr;

    if (mFlags.isOn(Flag::_100)) {
        Manager::instance()->decrementAliveEventFlowCount();
        mFlags.reset(Flag::_100);
    }

    if (mFlags.isOn(Flag::_400000000000))
        act::Awareness::instance()->setEventActive(false);

    mHandle.~Handle();

    mList3.unlink();
    mList2.unlink();
    mList1.unlink();

    // Reset the metadata pack's entry count.
    reinterpret_cast<u32*>(reinterpret_cast<u8*>(&mMetaDataPack) + 0x18)[0] = 0;
}

BaseProcLinkForEvent* Event::getBaseProcLink() const {
    return mContext->getBaseProcLinkForEvent();
}

bool Event::byte3FlagIsSet() const {
    return mFlags.isOn(Flag::_1000000);
}

void Event::setupActors() {
    mActorManager->setEventResource(mResource);
    mActorManager->allocActors(mResource->getBindings(), mHeap, mEventFlow);
    mFlags.set(Flag::_1);
}

void Event::initActors() {
    mActorManager->initActors(mResource->getBindings());
}

// NON_MATCHING: the original compares mEventType against the movie event type twice; the
// compiler folds the two identical comparisons into one.
bool Event::isEventTypeNotMovieWithNoPath() const {
    return mEventType != 3;
}

bool Event::calc() {
    sCurrentEvent = this;
    const bool result = mFlowBase->calc();
    sCurrentEvent = nullptr;
    ++mFrame;
    return result;
}

void Event::initEventAndReport(bool update_active_event) {
    mFlags.reset(Flag::_8);
    mFlags.reset(Flag::_40000000000);
    if (update_active_event)
        mFlags.set(Flag::_40000000000);

    mResource = new (mHeap, 8) EventResource(mHeap);
    mActorManager = new (mHeap, 8) ActorManager(this);

    sCurrentEvent = this;

    PlayReportMgr* report_mgr = PlayReportMgr::instance();
    if (report_mgr) {
        const sead::SafeString message = "Event";
        const sead::SafeString data = getCurrentEventForReport();
        report_mgr->reportDebug(message, data);
    }

    mFlowBase->m4();
    sCurrentEvent = nullptr;

    if (mFlags.isOn(Flag::_400000000000))
        act::Awareness::instance()->setEventActive(true);

    mFlags.set(Flag::_20000000000);
}

// NON_MATCHING: the compiler assigns the local Builder and the temporary nothrow object different
// stack slots than the original, so the frame-relative offsets differ.
void Event::init() {
    mActorManager->reset();
    m11();

    evfl::MetaDataPack::Builder builder;
    builder.SetNumEntries(64);
    builder.CalcMemSize();

    const s32 meta_data_size = builder.GetRequiredSize();
    _120 = new (mHeap, std::nothrow_t()) u8[meta_data_size];
    builder.Build(&mMetaDataPack, ore::Buffer{static_cast<char*>(_120), meta_data_size});

    mFlowBase->init(&mMetaDataPack, mContext->getBaseProcLinkForEvent());

    if ((mFlags.getDirect() & 0x1000100) == 0x1000000) {
        Manager::instance()->incrementAliveEventFlowCount();
        mFlags.set(Flag::_100);
    }

    initNoPauseActors();
}

// NON_MATCHING: the original inlines the duplicate event type comparison into this function and
// stores its value on the stack; the compiler merges the two comparisons and uses one fewer slot.
void Event::acquireEventFlow() {
    EventFlow* flow =
        Manager::instance()->getEventFlowMgr()->acquireEventFlow(mEventName, mEntryPointName);

    if (!flow) {
        m15();
    } else {
        if (mResource)
            delete mResource;

        mResource = flow->getResource();
        mEventFlow = flow;
    }

    const u64 flags = mFlags.getDirect();
    bool do_proc;
    if ((flags & 0x200000000) != 0)
        do_proc = isEventTypeNotMovieWithNoPath();
    else
        do_proc = (flags & 0x1000000) != 0;
    if (do_proc) {
        act::BaseProc* proc =
            mContext->getBaseProcLinkForEvent()->getLink().getProc(nullptr, nullptr);
        act::Actor* actor = sead::DynamicCast<act::Actor>(proc);
        if (actor)
            actor->setEvent(this, nullptr);
    }

    mFlags.set(Flag::_2);
}

// NON_MATCHING: the compiler assigns the event and the process manager to different registers and
// stack slots than the original; the instruction sequence and the logic are otherwise the same.
void Event::initNoPauseActors() {
    const char* name = nullptr;
    if (!mDemoIter.tryGetStringByKey(&name, "no_pause_actors"))
        return;

    act::BaseProcMgr* mgr = act::BaseProcMgr::instance();
    sead::CriticalSection* cs = mgr->lockProcMap();
    const auto filters =
        act::BaseProcMgr::ProcFilter::Sleeping | act::BaseProcMgr::ProcFilter::Initializing;
    for (act::BaseProc* proc = mgr->getNextProc(cs, nullptr, filters); proc != nullptr;
         proc = mgr->getNextProc(cs, proc, filters)) {
        act::Actor* actor = sead::DynamicCast<act::Actor>(proc);
        if (!actor)
            continue;
        if (actor->checkFlag(act::Actor::ActorFlag::_25))
            continue;

        const sead::SafeString actor_name = actor->getName();
        const sead::SafeString string = name;
        const sead::SafeString delimiter = ",";
        for (auto it = string.tokenBegin(delimiter); it != string.tokenEnd(delimiter); ++it) {
            sead::FixedSafeString<64> token;
            it.get(&token);
            if (actor_name.findIndex(token) != -1)
                actor->setEvent(this, nullptr);
        }
    }
    mgr->unlockProcMap();
}

}  // namespace ksys::evt
