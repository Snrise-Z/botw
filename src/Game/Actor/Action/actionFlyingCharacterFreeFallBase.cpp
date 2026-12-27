#include "Game/Actor/Action/actionFlyingCharacterFreeFallBase.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Sound/sndSound.h"

namespace uking::action {

FlyingCharacterFreeFallBase::FlyingCharacterFreeFallBase(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

FlyingCharacterFreeFallBase::~FlyingCharacterFreeFallBase() = default;

bool FlyingCharacterFreeFallBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: The controller null test and the setup for the motion type change are reordered.
void FlyingCharacterFreeFallBase::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    mCCAccessor.changeMotionType(cc, ksys::act::MotionType::InAir);
    act::getActorRotationMatrix(&mActorRotationMtx, mActor);
    // Only the background ground test is used on entry, not the virtual landing check.
    mIsOnGround = act::isBgGroundHit(mActor, false);
    if (mIsOnGround)
        land();
    else
        startFalling();
}

void FlyingCharacterFreeFallBase::leave_() {
    if (*mIsSetBackLastState_s)
        mCCAccessor.resetMotionType(mCCAccessor.getCharacterController(mActor));
}

void FlyingCharacterFreeFallBase::loadParams_() {
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mIsControlRotation_s, "IsControlRotation");
    getStaticParam(&mIsSetBackLastState_s, "IsSetBackLastState");
}

inline void FlyingCharacterFreeFallBase::startFalling() {
    if (auto* list = mActor->getASList())
        list->setObjectStateFlag(0x42, 0x11, true, 0);
    onFallStart();
    playFallAS();
}

inline void FlyingCharacterFreeFallBase::land() {
    ksys::snd::searchAndEmitSLink(mActor, "FallGround", false);
    if (auto* list = mActor->getASList())
        list->setObjectStateFlag(0x42, 0x11, false, 0);
    onLand();
    playOnGroundAS();
}

void FlyingCharacterFreeFallBase::onFallStart() {}

void FlyingCharacterFreeFallBase::playFallAS() {}

void FlyingCharacterFreeFallBase::onLand() {}

void FlyingCharacterFreeFallBase::playOnGroundAS() {}

void FlyingCharacterFreeFallBase::calcOnGround(ksys::phys::CharacterController* cc) {}

void FlyingCharacterFreeFallBase::calc_() {
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    if (isOnGround()) {
        if (!mIsOnGround)
            land();
        mIsOnGround = true;
        calcOnGround(cc);
    } else {
        if (mIsOnGround)
            startFalling();
        mIsOnGround = false;
        calcInAir(cc);
    }
}

// NON_MATCHING: The length calculation adds the squared Z component on the opposite side.
void FlyingCharacterFreeFallBase::calcInAir(ksys::phys::CharacterController* cc) {
    act::dampCharacterControllerVelocityExceptAlongDir(cc, cc->mGravity, *mPosReduceRatio_s);
    if (*mIsControlRotation_s) {
        sead::Vector3f up = mActor->getVelocity();
        up = -up;
        up.normalize();
        if (up.x == 0.0f && up.y == 0.0f && up.z == 0.0f)
            up = -cc->mGravityDir;
        act::getActorRotationMatrix(&mActorRotationMtx, mActor);
        act::chaseMtx33YAxisVFR(&mActorRotationMtx, up, 0.3f, sead::Mathf::pi() * 2, 0.0f);
        act::setCharacterControllerRotationMatrix(&mActorRotationMtx, cc);
    } else {
        act::dampCharacterControllerAngularVelocity(cc, *mRotReduceRatio_s);
    }
}

bool FlyingCharacterFreeFallBase::isOnGround() {
    auto* actor = mActor;
    return act::hasSteepContact(actor, false) || act::isBgGroundHit(actor, false);
}

}  // namespace uking::action
