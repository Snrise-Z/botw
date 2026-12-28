#include "Game/Actor/Action/actionTackleMove.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

TackleMove::TackleMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

TackleMove::~TackleMove() = default;

bool TackleMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void TackleMove::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    auto* cc = actor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    sead::Vector3f front;
    actor->getMtx().getBase(front, 2);
    front.normalize();
    act::setCharacterControllerFrontDir(cc, front);
    act::getActorRotationMatrix(&mRotationMtx, actor);
    mBlockedTimer.reset(0.0f, 1.0f);
}

void TackleMove::leave_() {
    ksys::act::ai::Action::leave_();
}

void TackleMove::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFailAngle_s, "FailAngle");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mFinRadius_s, "FinRadius");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void TackleMove::calc_() {
    ksys::act::ai::Action::calc_();
}

void TackleMove::getTargetPos(sead::Vector3f* out) {
    out->set(*mTargetPos_d);
}

f32 TackleMove::getTargetSpeed() {
    return *mSpeed_s;
}

f32 TackleMove::getSpeedChaseRatio() {
    return 0.2f;
}

}  // namespace uking::action
