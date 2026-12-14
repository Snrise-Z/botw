#include "Game/Actor/Action/actionChanegToLog.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Effect/eftXLinkEffect.h"

namespace uking::action {

ChanegToLog::ChanegToLog(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ChanegToLog::~ChanegToLog() = default;

bool ChanegToLog::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ChanegToLog::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    // Actors with the second tag but not the first get their model unit swapped.
    if (!ksys::act::hasTag(actor, 0x023f59a2) && ksys::act::hasTag(actor, 0x170cf1e2))
        uking::ai::switchModelUnitVisibility(actor, 1, 0);

    mFlags.set(Flag::Changeable);
    setFinished();

    if (!actor->getMapObject())
        ksys::eft::searchAndEmitELink(actor, "Leaf");
}

void ChanegToLog::leave_() {
    ksys::act::ai::Action::leave_();
}

void ChanegToLog::loadParams_() {}

void ChanegToLog::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
