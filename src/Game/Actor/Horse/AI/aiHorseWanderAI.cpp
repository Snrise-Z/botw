#include "Game/Actor/Horse/AI/aiHorseWanderAI.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Horse/actHorseBase.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

HorseWanderAI::HorseWanderAI(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

HorseWanderAI::~HorseWanderAI() = default;

// NON_MATCHING: pure codegen difference. The stack slots of the parameter pack and of the string
// temporary are assigned in the opposite order, and the actor pointer is reloaded from the class
// instead of being kept in a register; the calls and the resulting child selection are identical.
void HorseWanderAI::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::InlineParamPack pack;

    auto* horse = sead::DynamicCast<uking::act::HorseBase>(mActor);
    auto* rideable = mActor->getRideable();

    // A horse that is already being ridden uses the plain move action.
    if (rideable && rideable->getProcLink().mAppliedRideState == 1) {
        changeChild("移動", &pack);
        return;
    }

    if (!horse) {
        changeChild("移動", &pack);
        return;
    }

    // Follow the leader horse when the horse is linked to one, or walk along the rail the horse
    // is placed on.
    if (horse->mLeaderLink.hasProc()) {
        pack.addActor(horse->mLeaderLink, "TargetActor", -1);
        pack.addFloat(0.0f, "DistanceKept", -1);
        changeChild("移動(リーダーあり)", &pack);
        return;
    }

    if (horse->mRail) {
        changeChild("移動(パスあり)", &pack);
        return;
    }

    changeChild("移動", &pack);
}

void HorseWanderAI::calc_() {
    auto* child = getCurrentChild();
    if (!child)
        return;

    if (child->isFinished())
        setFinished();
    else if (child->isFailed())
        setFailed();
}

void HorseWanderAI::leave_() {
    ksys::act::ai::Ai::leave_();
}

void HorseWanderAI::loadParams_() {}

}  // namespace uking::ai
