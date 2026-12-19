#include "Game/Actor/Action/actionCheckExistenceOfParticipant.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Event/evtActor.h"
#include "KingSystem/Event/evtActorManager.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtManager.h"

namespace uking::action {

CheckExistenceOfParticipant::CheckExistenceOfParticipant(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

CheckExistenceOfParticipant::~CheckExistenceOfParticipant() = default;

bool CheckExistenceOfParticipant::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void CheckExistenceOfParticipant::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void CheckExistenceOfParticipant::leave_() {
    ksys::act::ai::Action::leave_();
}

void CheckExistenceOfParticipant::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mInstanceName_d, "InstanceName");
}

void CheckExistenceOfParticipant::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* event = ksys::evt::Manager::instance()->getActiveEvent();
    if (!event)
        return;

    const auto* actor_manager = event->getActorManager();
    if (!actor_manager)
        return;

    if (auto* event_actor = actor_manager->getActorByName(mActorName_d, mInstanceName_d)) {
        if (!event_actor->getProcLink().hasProc())
            return;
        setFinished();
    } else {
        sead::FixedSafeString<128> event_name;
        sead::FixedSafeString<128> flow_path;
        ksys::evt::getActiveEventFlowPath(mActor, &event_name, &flow_path);
        sead::FixedSafeString<128> path;
        ksys::evt::getActiveEventFlowPath(mActor, &path);
        setFailed();
    }

    mFlags.set(Flag::Changeable);
}

}  // namespace uking::action
