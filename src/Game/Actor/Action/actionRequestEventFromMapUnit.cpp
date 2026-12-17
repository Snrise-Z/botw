#include "Game/Actor/Action/actionRequestEventFromMapUnit.h"

#include "Game/Event/eventDemoCall.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::action {

RequestEventFromMapUnit::RequestEventFromMapUnit(const InitArg& arg) : ksys::act::ai::Action(arg) {}

RequestEventFromMapUnit::~RequestEventFromMapUnit() = default;

bool RequestEventFromMapUnit::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void RequestEventFromMapUnit::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!mASKey_s.isEmpty())
        playAS(mASKey_s.cstr(), false, 0, 0, -1.0f);
}

void RequestEventFromMapUnit::leave_() {
    ksys::act::ai::Action::leave_();
}

void RequestEventFromMapUnit::loadParams_() {
    getStaticParam(&mIsWaitStartEvent_s, "IsWaitStartEvent");
    getStaticParam(&mASKey_s, "ASKey");
    getMapUnitParam(&mEventFlowName_m, "EventFlowName");
    getMapUnitParam(&mEventFlowEntryName_m, "EventFlowEntryName");
}

void RequestEventFromMapUnit::calc_() {
    uking::event::callEvent(mActor, mEventFlowName_m, mEventFlowEntryName_m, true, false);

    if (*mIsWaitStartEvent_s) {
        if (mActor->getAiInhibitor() ||
            (mActor->getMapObject() &&
             mActor->getMapObject()->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered))) {
            auto* event_mgr = ksys::evt::Manager::instance();
            if (event_mgr &&
                event_mgr->isActiveEventNameEqualTo(mEventFlowName_m, mEventFlowEntryName_m)) {
                setFinished();
            }
        }
    } else {
        if (isFinishedAS(0, 0))
            setFinished();
    }
}

}  // namespace uking::action
