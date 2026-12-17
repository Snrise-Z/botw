#include "Game/Actor/Action/actionHoverPredictVacuumShoot.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

HoverPredictVacuumShoot::HoverPredictVacuumShoot(const InitArg& arg) : PredictVacuumShoot(arg) {}

HoverPredictVacuumShoot::~HoverPredictVacuumShoot() = default;

bool HoverPredictVacuumShoot::init_(sead::Heap* heap) {
    return PredictVacuumShoot::init_(heap);
}

void HoverPredictVacuumShoot::enter_(ksys::act::ai::InlineParamPack* params) {
    PredictVacuumShoot::enter_(params);

    auto* cc = mActor->getCharacterController();
    if (!cc)
        return setFailed();

    mCCAccessor.changeMotionType(cc, ksys::act::MotionType::Hover);
}

void HoverPredictVacuumShoot::leave_() {
    mCCAccessor.resetMotionType(mActor->getCharacterController());
    PredictVacuumShoot::leave_();
}

void HoverPredictVacuumShoot::loadParams_() {
    PredictVacuumShoot::loadParams_();
}

void HoverPredictVacuumShoot::calc_() {
    PredictVacuumShoot::calc_();
}

void HoverPredictVacuumShoot::applyPosReduceRatio() {
    uking::act::dampLinearVelocity(mActor, *mPosReduceRatio_s);
}

}  // namespace uking::action
