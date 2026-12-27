#include "Game/Actor/Action/actionForkVacuumShootToTarget.h"

namespace uking::action {

ForkVacuumShootToTarget::ForkVacuumShootToTarget(const InitArg& arg)
    : ksys::act::ai::Action(arg), mVacuumShoot(mActor) {}

ForkVacuumShootToTarget::~ForkVacuumShootToTarget() = default;

bool ForkVacuumShootToTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkVacuumShootToTarget::enter_(ksys::act::ai::InlineParamPack*) {
    mFlags.set(Flag::Changeable);
    if (act::enterVacuumShootHelper(&mVacuumShoot, this))
        mVacuumShoot.mIsReuseBullet = *mIsReuseBullet_s;
    else
        setFailed();
}

void ForkVacuumShootToTarget::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkVacuumShootToTarget::loadParams_() {
    act::loadVacuumShootParams(&mVacuumShoot, this);
    getStaticParam(&mIsReuseBullet_s, "IsReuseBullet");
}

void ForkVacuumShootToTarget::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
