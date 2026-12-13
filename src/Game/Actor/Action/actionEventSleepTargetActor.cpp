#include "Game/Actor/Action/actionEventSleepTargetActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Event/evtManager.h"

namespace uking::action {

EventSleepTargetActor::EventSleepTargetActor(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventSleepTargetActor::~EventSleepTargetActor() = default;

bool EventSleepTargetActor::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventSleepTargetActor::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mInstanceName_d, "InstanceName");
}

bool EventSleepTargetActor::oneShot_() {
    ksys::act::ActorLinkConstDataAccess accessor;
    auto* link = ksys::evt::Manager::instance()->getBaseProcLinkFromActiveEvent(mActorName_d,
                                                                                mInstanceName_d);
    if (link) {
        ksys::act::acquireActor(link, &accessor);
        if (accessor.hasProc())
            accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
    }
    return true;
}

}  // namespace uking::action
