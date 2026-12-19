#include "Game/Actor/Action/actionWaitForASTriggerEvent.h"

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/AS/ASEventList.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Event/evtManager.h"

namespace {

// Maps the EventType parameter to the AS event id that is waited for. Only the first entry is
// ever used: the original only indexes the table with the event type when the type is zero.
const s32 cEventIds[] = {0x48, 0, 0, 0, 0, 0};

}  // namespace

namespace uking::action {

WaitForASTriggerEvent::WaitForASTriggerEvent(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WaitForASTriggerEvent::~WaitForASTriggerEvent() = default;

bool WaitForASTriggerEvent::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WaitForASTriggerEvent::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void WaitForASTriggerEvent::leave_() {
    ksys::act::ai::Action::leave_();
}

void WaitForASTriggerEvent::loadParams_() {
    getDynamicParam(&mEventType_d, "EventType");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

void WaitForASTriggerEvent::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* manager = ksys::evt::Manager::instance();

    sead::FixedSafeString<128> event_name;
    sead::FixedSafeString<128> flow_path;
    ksys::evt::getActiveEventFlowPath(nullptr, &event_name, &flow_path);

    auto* link = manager->getBaseProcLinkFromActiveEvent(mActorName_d, mUniqueName_d);
    if (!link || !link->hasProc()) {
        setFailed();
        return;
    }

    auto* actor = sead::DynamicCast<ksys::act::Actor>(link->getProc(nullptr, nullptr));
    if (!actor)
        return;

    // The original looks the unique name up but does not use it.
    actor->getUniqueName();

    auto* as_list = actor->getASList();
    if (!as_list) {
        setFailed();
        return;
    }

    ksys::as::ASEventList events;
    const s32 event_id = *mEventType_d == 0 ? cEventIds[*mEventType_d] : cEventIds[0];
    if (as_list->collectASEvents(&events, event_id, 0, 0, &ksys::as::collectASEventsForFirstSlot, 0,
                                 true))
        setFinished();
}

}  // namespace uking::action
