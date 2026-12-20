#include "Game/Actor/Action/actionVacuumedItemShootToTarget.h"

namespace uking::action {

// NON_MATCHING: the compiler additionally emits the default construction of the sead::SafeString
// inside mVacuumShoot, which constructVacuumShootHelper() re-initialises immediately afterwards;
// only those extra stores differ, every call and stored value is the same.
VacuumedItemShootToTarget::VacuumedItemShootToTarget(const InitArg& arg) : OnetimeStopASPlay(arg) {
    uking::act::constructVacuumShootHelper(&mVacuumShoot, mActor);
}

VacuumedItemShootToTarget::~VacuumedItemShootToTarget() = default;

bool VacuumedItemShootToTarget::init_(sead::Heap* heap) {
    return uking::act::initVacuumShootHelper(&mVacuumShoot);
}

void VacuumedItemShootToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    OnetimeStopASPlay::enter_(params);

    if (uking::act::enterVacuumShootHelper(&mVacuumShoot, this))
        mVacuumShoot.mIsReuseBullet = *mIsReuseBullet_s;
    else
        setFailed();
}

void VacuumedItemShootToTarget::leave_() {
    OnetimeStopASPlay::leave_();
}

void VacuumedItemShootToTarget::loadParams_() {
    OnetimeStopASPlay::loadParams_();
    uking::act::loadVacuumShootParams(&mVacuumShoot, this);
    getStaticParam(&mIsReuseBullet_s, "IsReuseBullet");
}

void VacuumedItemShootToTarget::calc_() {
    if (isFinished() || isFailed())
        return;

    OnetimeStopASPlay::calc_();

    if (uking::act::checkASShootEventTriggered(&mVacuumShoot))
        shootVacuumedItem();
}

void VacuumedItemShootToTarget::shootVacuumedItem() {
    uking::act::shootVacuumedActorAtPredictedTarget(&mVacuumShoot);
}

}  // namespace uking::action
