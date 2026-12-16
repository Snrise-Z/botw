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
#include "KingSystem/Event/evtEventFlowControl.h"
#include "KingSystem/Event/evtEventFlowMgr.h"
#include "KingSystem/Event/evtEventResource.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/System/PlayReportMgr.h"

namespace ksys::evt {

Event* sCurrentEvent = nullptr;

// NON_MATCHING: the compiler orders the member destructor and the intrusive list updates
// differently from the original; the logic is otherwise identical.
Event::~Event() {
    sCurrentEvent = this;

    if (!mFlags.isOn(Flag::EventFlowAcquired)) {
        if (mResource && (mResource->mFlags & 0x800) == 0)
            delete mResource;
    }

    if (!mFlags.isOn(Flag::ActorsAllocated)) {
        if (mActorManager)
            delete mActorManager;
    }

    if (mFlowBase)
        mFlowBase->destroy();

    if (mMetaDataPackBuffer)
        operator delete[](mMetaDataPackBuffer);

    sCurrentEvent = nullptr;

    if (mFlags.isOn(Flag::CountedAsAliveEventFlow)) {
        Manager::instance()->decrementAliveEventFlowCount();
        mFlags.reset(Flag::CountedAsAliveEventFlow);
    }

    if (mFlags.isOn(Flag::ActivatesAwareness))
        act::Awareness::instance()->setEventActive(false);

    mMetaEntriesNum = 0;
}

void Event::leaveEvent() {}

void* Event::getEventObject() {
    return nullptr;
}

void Event::handleEventTag(s32) {}

bool Event::isFrameReached(const evfl::TimelineObj*) {
    return false;
}

// NON_MATCHING: the compiler materialises the addresses of the static guard variables differently
// (an extra address computation); the instruction sequence is otherwise equivalent.
const char* getCurrentEventForReport() {
    if (sCurrentEventFlow) {
        static sead::FixedSafeString<128> event_flow_info;
        event_flow_info.format("[evt:%s<%s>]", sCurrentEventFlow->getEventName().cstr(),
                               sCurrentEventFlow->getEntryPointName().cstr());
        return event_flow_info.cstr();
    }

    if (sCurrentEvent) {
        static sead::FixedSafeString<128> event_info;
        event_info.format("[evt:%s<%s>]", sCurrentEvent->getEventName().cstr(),
                          sCurrentEvent->getEntryPointName().cstr());
        return event_info.cstr();
    }

    return "[evt ファイル不明]";
}

BaseProcLinkForEvent* Event::getBaseProcLink() const {
    return mContext->getBaseProcLinkForEvent();
}

bool Event::byte3FlagIsSet() const {
    return mFlags.isOn(Flag::PauseNonDemoMembers);
}

void Event::setupActors() {
    mActorManager->setEventResource(mResource);
    mActorManager->allocActors(mResource->getBindings(), mHeap, mEventFlow);
    mFlags.set(Flag::ActorsAllocated);
}

void Event::initActors() {
    mActorManager->initActors(mResource->getBindings());
}

bool Event::calc() {
    sCurrentEvent = this;
    const bool result = mFlowBase->calc();
    sCurrentEvent = nullptr;
    ++mFrame;
    return result;
}

void Event::initEventAndReport(bool update_active_event) {
    mFlags.reset(Flag::IsPaused);
    mFlags.reset(Flag::IsActiveEvent);
    if (update_active_event)
        mFlags.set(Flag::IsActiveEvent);

    mResource = new (mHeap, 8) EventResource(mHeap);
    mActorManager = new (mHeap, 8) ActorManager(this);

    sCurrentEvent = this;

    PlayReportMgr* report_mgr = PlayReportMgr::instance();
    if (report_mgr) {
        const sead::SafeString message = "Event";
        const sead::SafeString data = getCurrentEventForReport();
        report_mgr->reportDebug(message, data);
    }

    mFlowBase->start();
    sCurrentEvent = nullptr;

    if (mFlags.isOn(Flag::ActivatesAwareness))
        act::Awareness::instance()->setEventActive(true);

    mFlags.set(Flag::IsInitialized);
}

void Event::init() {
    mActorManager->reset();
    initFlow();

    evfl::MetaDataPack::Builder builder;
    builder.SetNumEntries(64);
    builder.CalcMemSize();

    const s32 meta_data_size = builder.GetRequiredSize();
    mMetaDataPackBuffer = new (mHeap, std::nothrow_t()) u8[meta_data_size];
    auto* meta_data_pack = reinterpret_cast<evfl::MetaDataPack*>(mMetaDataPackStorage);
    builder.Build(meta_data_pack,
                  ore::Buffer{reinterpret_cast<char*>(mMetaDataPackBuffer), meta_data_size});

    mFlowBase->init(meta_data_pack, mContext->getBaseProcLinkForEvent());

    if ((mFlags.getDirect() & 0x1000100) == 0x1000000) {
        Manager::instance()->incrementAliveEventFlowCount();
        mFlags.set(Flag::CountedAsAliveEventFlow);
    }

    initNoPauseActors();
}

// NON_MATCHING: the original inlines the duplicate event type comparison into this function and
// stores its value on the stack; the compiler merges the two comparisons and uses one fewer slot.
void Event::acquireEventFlow() {
    EventFlow* flow =
        Manager::instance()->getEventFlowMgr()->acquireEventFlow(mName, mEntryPointName);

    if (!flow) {
        initResource();
    } else {
        if (mResource)
            delete mResource;

        mResource = flow->getResource();
        mEventFlow = flow;
    }

    const u64 flags = mFlags.getDirect();
    bool do_proc;
    if ((flags & 0x200000000) != 0)
        do_proc = mEventType != 3;
    else
        do_proc = (flags & 0x1000000) != 0;
    if (do_proc) {
        act::BaseProc* proc =
            mContext->getBaseProcLinkForEvent()->getLink().getProc(nullptr, nullptr);
        act::Actor* actor = sead::DynamicCast<act::Actor>(proc);
        if (actor)
            actor->setEvent(this, nullptr);
    }

    mFlags.set(Flag::EventFlowAcquired);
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
        if (actor->checkFlag(act::Actor::ActorFlag::IsDeleted))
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
