#include "Game/Actor/Action/actionFlyingCharacterFreeFallDie.h"

namespace uking::action {

FlyingCharacterFreeFallDie::FlyingCharacterFreeFallDie(const InitArg& arg)
    : FlyingCharacterFreeFallBase(arg) {}

FlyingCharacterFreeFallDie::~FlyingCharacterFreeFallDie() = default;

bool FlyingCharacterFreeFallDie::init_(sead::Heap* heap) {
    return FlyingCharacterFreeFallBase::init_(heap);
}

void FlyingCharacterFreeFallDie::enter_(ksys::act::ai::InlineParamPack* params) {
    FlyingCharacterFreeFallBase::enter_(params);
    act::disableAttClientsAndTgtBodyContact(mActor);
}

void FlyingCharacterFreeFallDie::leave_() {
    FlyingCharacterFreeFallBase::leave_();
}

void FlyingCharacterFreeFallDie::loadParams_() {
    FlyingCharacterFreeFallBase::loadParams_();
    getStaticParam(&mPosReduceRatioOnGround_s, "PosReduceRatioOnGround");
    getStaticParam(&mRotReduceRatioOnGround_s, "RotReduceRatioOnGround");
    getStaticParam(&mFallAS_s, "FallAS");
    getStaticParam(&mOnGroundAS_s, "OnGroundAS");
}

void FlyingCharacterFreeFallDie::calc_() {
    FlyingCharacterFreeFallBase::calc_();
}

void FlyingCharacterFreeFallDie::onFallStart() {
    if (!mFallAS_s.isEmpty())
        playAS(mFallAS_s.cstr(), true, 0, 0, -1.0f);
}

void FlyingCharacterFreeFallDie::onLand() {
    if (!mOnGroundAS_s.isEmpty())
        playAS(mOnGroundAS_s.cstr(), true, 0, 0, -1.0f);
}

void FlyingCharacterFreeFallDie::calcInAir(ksys::phys::CharacterController* cc) {
    FlyingCharacterFreeFallBase::calcInAir(cc);
}

// NON_MATCHING: Both up vectors reuse the same temporary instead of separate chase paths.
void FlyingCharacterFreeFallDie::calcOnGround(ksys::phys::CharacterController* cc) {
    act::dampCharacterControllerVelocityExceptAlongDir(cc, cc->mGravity,
                                                       *mPosReduceRatioOnGround_s);
    if (*mIsControlRotation_s)
        alignToGround(cc);
    else
        act::dampCharacterControllerAngularVelocity(cc, *mRotReduceRatioOnGround_s);
    if (isFinishedAS(0, 0))
        setFinished();
    else
        FlyingCharacterFreeFallBase::calcOnGround(cc);
}

}  // namespace uking::action
