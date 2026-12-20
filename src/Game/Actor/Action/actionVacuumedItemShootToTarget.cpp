#include "Game/Actor/Action/actionVacuumedItemShootToTarget.h"

namespace uking::action {

// NON_MATCHING: the compiler emits a call to VacuumShoot's out-of-line default constructor
// (which initialises the sead::SafeString that constructVacuumShootHelper() re-initialises right
// after) instead of inlining those stores; the only difference is that extra call, every other
// call and stored value is the same.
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
