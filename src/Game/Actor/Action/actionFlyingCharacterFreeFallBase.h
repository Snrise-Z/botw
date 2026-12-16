#pragma once

#include <math/seadMatrix.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"

namespace ksys::phys {
class CharacterController;
}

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

    /// Plays the animation used while the actor is falling.
    virtual void playFallAS() {}
    /// Called when the actor starts falling.
    virtual void onFallStart() {}
    /// Applies the falling movement of the actor.
    virtual void calcInAir(ksys::phys::CharacterController* cc) {}
    /// Plays the animation used while the actor is on the ground.
    virtual void playOnGroundAS() {}
    /// Called when the actor lands.
    virtual void onLand() {}
    /// Applies the movement of the actor while it is on the ground.
    virtual void calcOnGround(ksys::phys::CharacterController* cc) {}
    /// Returns whether the actor has reached the ground and stopped falling.
    virtual bool isOnGround();

protected:
    void calc_() override;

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
};
KSYS_CHECK_SIZE_NX150(FlyingCharacterFreeFallBase, 0x70);

}  // namespace uking::action
