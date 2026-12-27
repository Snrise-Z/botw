#include "Game/Actor/Action/actionPredictVacuumShoot.h"

#include "Game/Actor/actActorUtil.h"

namespace uking::action {

PredictVacuumShoot::PredictVacuumShoot(const InitArg& arg)
    : ksys::act::ai::Action(arg), mVacuumShoot(mActor) {
    mHasTargetPos = false;
    mHasHoldTargetPos = false;
}

PredictVacuumShoot::~PredictVacuumShoot() = default;

bool PredictVacuumShoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void PredictVacuumShoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void PredictVacuumShoot::leave_() {
    ksys::act::ai::Action::leave_();
}

void PredictVacuumShoot::loadParams_() {
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mAngReduceRatio_s, "AngReduceRatio");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mIsReuseBullet_s, "IsReuseBullet");
    act::loadVacuumShootParams(&mVacuumShoot, this);
    act::loadVacuumShootTargetVelParam(&mVacuumShoot, this);
}

void PredictVacuumShoot::calc_() {
    ksys::act::ai::Action::calc_();
}

void PredictVacuumShoot::applyPosReduceRatio() {
    sead::Vector3f gravity;
    act::getActorGravity(&gravity, mActor);
    act::dampHorizontalLinearVelocity(mActor, gravity, *mPosReduceRatio_s);
}

}  // namespace uking::action
