#include "Game/Actor/Action/actionForkGanonBeastBeamShoot.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::action {

ForkGanonBeastBeamShoot::ForkGanonBeastBeamShoot(const InitArg& arg) : ksys::act::ai::Action(arg) {
    act::initBeamHelper(&mBeamHelper, getActor());
    mIsShooting = false;
}

ForkGanonBeastBeamShoot::~ForkGanonBeastBeamShoot() {
    act::finalizeBeamActor(&mBeamHelper);
}

bool ForkGanonBeastBeamShoot::init_(sead::Heap* heap) {
    sead::Vector3f dir = *mBeamDir_s;
    dir.normalize();
    act::createBeamActor(&mBeamHelper, heap, mBeamActorName_s, mBeamActorKey_s, mBeamBoneName_s,
                         *mMuzzleOffset_s, dir, *mBeamRange_s, 250.0f, -1);
    return true;
}

void ForkGanonBeastBeamShoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void ForkGanonBeastBeamShoot::leave_() {
    if (mIsShooting) {
        mIsShooting = false;
        act::sendBeamStopMessage(&mBeamHelper, false);
    }
}

void ForkGanonBeastBeamShoot::loadParams_() {
    getStaticParam(&mBeamRange_s, "BeamRange");
    getStaticParam(&mBeamBoneName_s, "BeamBoneName");
    getStaticParam(&mBeamActorKey_s, "BeamActorKey");
    getStaticParam(&mBeamActorName_s, "BeamActorName");
    getStaticParam(&mMuzzleOffset_s, "MuzzleOffset");
    getStaticParam(&mBeamDir_s, "BeamDir");
}

void ForkGanonBeastBeamShoot::calc_() {
    if (ai::checkASAttackEventActive(getActor(), nullptr, 0, 0)) {
        if (!mIsShooting) {
            mIsShooting = true;
            act::sendBeamStartMessage(&mBeamHelper, false);
        }
    } else if (mIsShooting) {
        mIsShooting = false;
        act::sendBeamStopMessage(&mBeamHelper, false);
    }
    act::updateBeamActor(&mBeamHelper);
}

}  // namespace uking::action
