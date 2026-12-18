#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class Catch : public ActionEx {
    SEAD_RTTI_OVERRIDE(Catch, ActionEx)
public:
    explicit Catch(const InitArg& arg);
    ~Catch() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Starts the animation named by the ASName parameter on the first sequence slot.
    virtual void playASName();

    // static_param at offset 0x20
    const int* mWeaponIdx_s{};
    // static_param at offset 0x28
    const float* mRotSpd_s{};
    // dynamic_param at offset 0x30
    ksys::act::BaseProcLink* mTargetWeapon_d{};
    // static_param at offset 0x38
    sead::SafeString mASName_s{};

    /* 0x48 */ sead::Matrix33f mRotationMtx{};
    /// How fast the actor is still moving; decays every frame and drives the controller speed.
    /* 0x6c */ ksys::VFRValue mMoveSpeed{};
    /// Rotation speed towards the weapon; its value bounds the rotation per frame.
    /* 0x78 */ ksys::VFRValue mRotSpd{};
    /// Whether the catch has already been performed (the actor grabbed at the weapon).
    /* 0x84 */ bool mIsCaught{};
    /// Whether the weapon could be equipped after the catch.
    /* 0x85 */ bool mIsEquipped{};
};
KSYS_CHECK_SIZE_NX150(Catch, 0x88);

}  // namespace uking::action
