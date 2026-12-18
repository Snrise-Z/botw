#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class LevelFlyMoveBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(LevelFlyMoveBase, ksys::act::ai::Action)
public:
    explicit LevelFlyMoveBase(const InitArg& arg);
    ~LevelFlyMoveBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual bool isTargetReached();
    virtual bool isWithinHorizontalFinRadius();
    virtual void getTargetPos(sead::Vector3f* out);
    virtual void updateMoveSpeed(f32 target_speed, ksys::VFRValue* speed);
    /// Writes the direction the action looks in to @a dir.
    virtual void getLookDir(sead::Vector3f* dir) {}
    /// Writes the direction the action moves in to @a dir.
    virtual void updateFrontDir(sead::Vector3f* dir) {}

    // static_param at offset 0x20
    const float* mXZSpeed_s{};
    // static_param at offset 0x28
    const float* mRotSpd_s{};
    // static_param at offset 0x30
    const float* mFinRotate_s{};
    // static_param at offset 0x38
    const float* mHorizontalFinRadius_s{};
    // static_param at offset 0x40
    const float* mVerticalFinLength_s{};
    // static_param at offset 0x48
    const float* mTargetHeightOffset_s{};
    // static_param at offset 0x50
    const float* mRotRatio_s{};
    // static_param at offset 0x58
    const float* mRiseSpeed_s{};
    // static_param at offset 0x60
    const float* mDownSpeed_s{};
    // static_param at offset 0x68
    const float* mCheckStopSpeed_s{};
    // static_param at offset 0x70
    const float* mVibrateMemoryStep_s{};
    // static_param at offset 0x78
    const float* mVibrateCheckFrame_s{};
    // static_param at offset 0x80
    const float* mVibrateStopCheck_s{};
    // static_param at offset 0x88
    const bool* mIsOverRise_s{};
    // static_param at offset 0x90
    const bool* mIsSlowDownNearGoal_s{};
    // dynamic_param at offset 0x98
    sead::Vector3f* mTargetPos_d{};
    // aitree_variable at offset 0xa0
    void* mRefPosVibrateChecker_a{};
    // 0xa8: the rest of the layout has not been modelled yet. The constructor initialises two
    // VFR values at 0xa8 and 0xb4, three pointers at 0xc0..0xd0, a VFR value at 0xfc, a pointer at
    // 0x108, a character controller accessor at 0x110 and a fly-height checker at 0x118.
    u8 _a8[0x90];
};

}  // namespace uking::action
