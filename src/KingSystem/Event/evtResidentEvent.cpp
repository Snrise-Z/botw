#include "KingSystem/Event/evtResidentEvent.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtEventFlow.h"
#include "KingSystem/Event/evtEventFlowMgr.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtMetadata.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace ksys::evt {

ResidentEvent::ResidentEvent() {
    mFlow = nullptr;
    mActor = nullptr;
}

ResidentEvent::~ResidentEvent() = default;

void ResidentEvent::initWithName(act::Actor* actor, const sead::SafeString& name,
                                 const sead::SafeString& entry_point) {
    unloadEvent();
    mBase.reset();

    Metadata metadata(name.cstr(), entry_point.cstr(), "");
    initWithEvent(actor, &metadata);
    mActor = actor;
}

void ResidentEvent::initWithEvent_(act::Actor* actor, const Metadata* metadata) {
    unloadEvent();
    initWithEvent(actor, metadata);
    mActor = actor;
}

bool ResidentEvent::callEvent(bool async) {
    Manager* manager = Manager::instance();
    if (!manager)
        return false;

    CallArg arg;
    arg.mUserData = nullptr;
    arg.mIsAsync = async;
    arg.mIsSkipStartInterval = mBase.mIsSkipStartInterval;
    arg.mIsDemoEvent = mBase.mIsDemoEvent;
    arg.mMetadata = &mBase.mMetadata;
    arg.mActor = mActor;
    return manager->callEvent(&arg);
}

// NON_MATCHING: the compiler places the MessageType temporary in a different stack slot; the call
// and the returned value are identical.
bool ResidentEvent::sendMessageToEventMgrActor(act::Actor* actor) {
    if (!actor)
        return false;

    Manager* manager = Manager::instance();
    if (!manager)
        return false;

    actor->sendMessageMaybe(*manager->getMsgTransceiverId(), MessageType(0x800002), this, true);
    return true;
}

bool ResidentEvent::loadEvent() {
    if (mFlow)
        return false;

    Manager* manager = Manager::instance();
    if (!manager)
        return false;

    EventFlowMgr* flow_mgr = manager->getEventFlowMgr();
    if (!flow_mgr)
        return false;

    mFlow = flow_mgr->loadSimple(mBase.mMetadata.getEventName().cstr(),
                                 mBase.mMetadata.getEntryPointName().cstr());
    return mFlow != nullptr;
}

void ResidentEvent::unloadEvent() {
    if (!mFlow)
        return;

    Manager* manager = Manager::instance();
    if (!manager)
        return;

    EventFlowMgr* flow_mgr = manager->getEventFlowMgr();
    if (!flow_mgr)
        return;

    flow_mgr->unload(mFlow);
    mFlow = nullptr;
}

}  // namespace ksys::evt
