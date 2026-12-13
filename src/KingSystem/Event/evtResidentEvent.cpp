#include "KingSystem/Event/evtResidentEvent.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtEventFlow.h"
#include "KingSystem/Event/evtEventFlowMgr.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtMetadata.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace ksys::evt {

// NON_MATCHING: the compiler redundantly re-stores the vtable pointer that the base constructor
// already set; ResidentEvent's vtable is identical to BaseProcLinkForEvent's.
ResidentEvent::ResidentEvent() : BaseProcLinkForEvent() {
    mFlow = nullptr;
    mActor = nullptr;
}

ResidentEvent::~ResidentEvent() = default;

void ResidentEvent::initWithName(act::Actor* actor, const sead::SafeString& name,
                                 const sead::SafeString& entry_point) {
    unloadEvent();
    reset();

    Metadata metadata(name.cstr(), entry_point.cstr(), "");
    initWithEvent(actor, &metadata);
    mActor = actor;
}

void ResidentEvent::initWithEvent_(act::Actor* actor, const Metadata* metadata) {
    unloadEvent();
    initWithEvent(actor, metadata);
    mActor = actor;
}

// NON_MATCHING: the compiler uses a one-byte store for CallArg::_30 where the original uses a
// word store; the initialized values and the call are identical.
bool ResidentEvent::callEvent(bool async) {
    Manager* manager = Manager::instance();
    if (!manager)
        return false;

    Manager::CallArg arg;
    arg._30 = 0;
    arg._40 = nullptr;
    arg._31 = async;
    arg._32 = _178;
    arg._33 = _179;
    arg.mMetadata = &mMetadata;
    arg.mActor = mActor;
    return manager->callEvent(&arg);
}

// NON_MATCHING: the compiler places the MessageType temporary in a different stack slot than the
// original; the call and the returned value are identical.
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

    mFlow =
        flow_mgr->loadSimple(mMetadata.getEventName().cstr(), mMetadata.getEntryPointName().cstr());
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
