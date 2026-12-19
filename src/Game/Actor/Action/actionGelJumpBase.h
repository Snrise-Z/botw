#pragma once

#include <math/seadMatrix.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class GelJumpBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(GelJumpBase, ksys::act::ai::Action)
public:
    explicit GelJumpBase(const InitArg& arg);
    ~GelJumpBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Emits the sound for the pre-jump attack with the given jump index.
    virtual void emitPreJumpAttackSound(u32 index) {}

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mJumpNum_s{};
    // static_param at offset 0x28
    const float* mMoveBoneRotRatio_s{};
    // static_param at offset 0x30
    const float* mMoveBoneRotSpeedMin_s{};
    // static_param at offset 0x38
    const float* mTurnSpeed_s{};
    // static_param at offset 0x40
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x48
    const float* mJumpHeight_s{};
    // static_param at offset 0x50
    sead::SafeString mASName_s{};
    // dynamic_param at offset 0x60
    sead::Vector3f* mTargetPos_d{};
    /// Number of jumps performed so far.
    // 0x68
    s32 mJumpCount{};
    /// The actor's rotation when the action was entered.
    // 0x6c
    sead::Matrix33f mInitialRotationMtx{};
    /// The rotation matrix that is rotated towards the target every frame and then applied to
    /// the actor.
    // 0x90
    sead::Matrix33f mRotationMtx{};
    /// The actor's speed when the action was entered.
    // 0xb4
    ksys::VFRValue mInitialSpeed{};
};

}  // namespace uking::action
