#include "Game/Actor/Action/actionSiteBossMove.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

SiteBossMove::SiteBossMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SiteBossMove::~SiteBossMove() = default;

bool SiteBossMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SiteBossMove::enter_(ksys::act::ai::InlineParamPack*) {
    if (!mActor->getCharacterController()) {
        setFailed();
        return;
    }

    playAS(mASName_s.cstr(), true, 0, 0, -1.0f);
    mVelocity = mActor->getVelocity();
    mSpeed = mActor->getVelocity().length();
    act::getActorRotationMatrix(&mRotation, mActor);
    mMoveDstPos = *mMoveDstPos_d;
    mFlags.set(Flag::Changeable);
    mFarDistanceTime = 0.0f;
}

void SiteBossMove::leave_() {
    ksys::act::ai::Action::leave_();
}

void SiteBossMove::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mAccRatio_s, "AccRatio");
    getStaticParam(&mUpdownSpeed_s, "UpdownSpeed");
    getStaticParam(&mAmplitude_s, "Amplitude");
    getStaticParam(&mRotateRate_s, "RotateRate");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveDstPos_d, "MoveDstPos");
}

void SiteBossMove::calc_() {
    ksys::act::ai::Action::calc_();
}

const sead::Vector3f* SiteBossMove::getTargetPos() {
    return mTargetPos_d;
}

}  // namespace uking::action
