#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace ksys::phys {
class CharacterController;
}

namespace uking::action {

class FreeMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(FreeMove, ksys::act::ai::Action)
public:
    explicit FreeMove(const InitArg& arg);
    ~FreeMove() override;

    bool isChangeable() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual bool initMove(ksys::phys::CharacterController* cc);
    virtual void calcMove(ksys::phys::CharacterController* cc);
    virtual bool isMoveFinished();
    virtual bool isMoveFailed();
    virtual f32 getMoveSpeed();
    virtual void updateMoveSpeed(f32 move_speed, ksys::phys::CharacterController* cc);

    void setMoveSpeedMaybe(f32 speed);

    /// Position the actor was at when the move started.
    /* 0x1c */ sead::Vector3f mStartPosition;
    /// Direction the actor is being moved in.
    /* 0x28 */ sead::Vector3f mDirection;
    /* 0x34 */ ksys::VFRValue mSpeed{};
    /* 0x40 */ u32 mMoveFrame{};
    /// The requested and adjusted target positions recorded by movement in water.
    /* 0x44 */ sead::Vector3f mRequestedTargetPos{0.0f, 0.0f, 0.0f};
    /* 0x50 */ sead::Vector3f mAdjustedTargetPos{0.0f, 0.0f, 0.0f};
    // static_param at offset 0x60
    const float* mSpeed_s{};
    // static_param at offset 0x68
    const float* mSpeedAddRate_s{};
    // static_param at offset 0x70
    const float* mAngleSpeed_s{};
    // static_param at offset 0x78
    const bool* mIsChangeable_s{};
    // static_param at offset 0x80
    const bool* mIsIgnoreSameAS_s{};
    // static_param at offset 0x88
    const bool* mAllowPitchRotation_s{};
    // static_param at offset 0x90
    sead::SafeString mASKeyName_s{};
    /// Motion type that was active when the action was entered; restored on leave.
    /* 0xa0 */ u32 mSavedMotionType{};
};
KSYS_CHECK_SIZE_NX150(FreeMove, 0xa8);

}  // namespace uking::action
