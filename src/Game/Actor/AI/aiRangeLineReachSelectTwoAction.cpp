#include "Game/Actor/AI/aiRangeLineReachSelectTwoAction.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

RangeLineReachSelectTwoAction::RangeLineReachSelectTwoAction(const InitArg& arg)
    : RangeSelectTwoAction(arg) {}

RangeLineReachSelectTwoAction::~RangeLineReachSelectTwoAction() = default;

bool RangeLineReachSelectTwoAction::init_(sead::Heap* heap) {
    return RangeSelectTwoAction::init_(heap);
}

void RangeLineReachSelectTwoAction::enter_(ksys::act::ai::InlineParamPack* params) {
    RangeSelectTwoAction::enter_(params);
}

void RangeLineReachSelectTwoAction::calc_() {
    RangeSelectTwoAction::calc_();
}

void RangeLineReachSelectTwoAction::leave_() {
    RangeSelectTwoAction::leave_();
}

void RangeLineReachSelectTwoAction::loadParams_() {
    RangeSelectTwoAction::loadParams_();
}

bool RangeLineReachSelectTwoAction::isFarFromTarget() const {
    if (RangeSelectTwoAction::isFarFromTarget())
        return true;

    sead::Vector3f actor_pos;
    mActor->getMtx().getTranslation(actor_pos);
    return !uking::act::navMeshCanReachTargetWithinAgentRadiusPlusMaybe(
        mActor, actor_pos, *mTargetPos_d, getWeaponReachDist(), nullptr, -1);
}

}  // namespace uking::ai
