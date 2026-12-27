#pragma once

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>

#include "Game/Actor/actActorUtil.h"

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

class FlyingCharacterFreeFallBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(FlyingCharacterFreeFallBase, ksys::act::ai::Action)
public:
    explicit FlyingCharacterFreeFallBase(const InitArg& arg);
    ~FlyingCharacterFreeFallBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Called when the actor starts falling.
    virtual void onFallStart();
    /// Plays the animation used while the actor is falling.
    virtual void playFallAS();
    /// Applies the falling movement of the actor.
    virtual void calcInAir(ksys::phys::CharacterController* cc);
    /// Called when the actor lands.
    virtual void onLand();
    /// Plays the animation used while the actor is on the ground.
    virtual void playOnGroundAS();
    /// Applies the movement of the actor while it is on the ground.
    virtual void calcOnGround(ksys::phys::CharacterController* cc);
    /// Returns whether the actor has reached the ground and stopped falling.
    virtual bool isOnGround();

protected:
    void calc_() override;

    void alignToGround(ksys::phys::CharacterController* cc) {
        act::getActorRotationMatrix(&mActorRotationMtx, mActor);
        sead::Vector3f normal;
        if (!cc->getGroundNormalMaybe(&normal))
            normal = -cc->mGravityDir;
        act::chaseMtx33YAxisVFR(&mActorRotationMtx, normal, 0.8f, sead::Mathf::pi() * 2, 0.0f);
        act::setCharacterControllerRotationMatrix(&mActorRotationMtx, cc);
    }

    // static_param at offset 0x20
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x28
    const float* mRotReduceRatio_s{};
    // static_param at offset 0x30
    const bool* mIsControlRotation_s{};
    // static_param at offset 0x38
    const bool* mIsSetBackLastState_s{};
    /// The rotation part of the actor's transform, refreshed on enter.
    /* 0x40 */ sead::Matrix33f mActorRotationMtx;
    /// Whether the actor was on the ground the last time it was checked.
    /* 0x64 */ bool mIsOnGround = false;
    /* 0x68 */ ksys::act::CCAccessor mCCAccessor;

private:
    void startFalling();
    void land();
};
KSYS_CHECK_SIZE_NX150(FlyingCharacterFreeFallBase, 0x70);

}  // namespace uking::action
