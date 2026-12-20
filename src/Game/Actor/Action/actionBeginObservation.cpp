#include "Game/Actor/Action/actionBeginObservation.h"

#include <prim/seadSafeString.h>

#include "KingSystem/Event/evtCallArg.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtMetadata.h"

namespace uking::action {

BeginObservation::BeginObservation(const InitArg& arg) : ksys::act::ai::Action(arg) {}

BeginObservation::~BeginObservation() = default;

bool BeginObservation::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void BeginObservation::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mEventFlowName_m.isEmpty() || mEventFlowEntryName_m.isEmpty())
        setFailed();
}

void BeginObservation::leave_() {
    ksys::act::ai::Action::leave_();
}

void BeginObservation::loadParams_() {
    getMapUnitParam(&mEventFlowName_m, "EventFlowName");
    getMapUnitParam(&mEventFlowEntryName_m, "EventFlowEntryName");
}

void BeginObservation::calc_() {
    if (isFailed())
        return;

    sead::FixedSafeString<64> event_name;
    event_name = mEventFlowName_m.cstr();
    // The event flow is called "SignalFlowchart", but one map parameter uses a different spelling.
    if (event_name == "SignalFlowChart")
        event_name = "SignalFlowchart";

    ksys::evt::Metadata metadata(event_name.cstr(), mEventFlowEntryName_m.cstr(), "EachFrame");

    ksys::evt::CallArg arg;
    arg.mUserData = nullptr;
    arg.mActor = mActor;
    arg.mMetadata = &metadata;

    if (auto* event_mgr = ksys::evt::Manager::instance()) {
        if (event_mgr->callEvent(&arg)) {
            setFinished();
        } else {
            setFailed();
            ksys::evt::Manager::instance()->stubbedRet0();
        }
    }
}

}  // namespace uking::action
