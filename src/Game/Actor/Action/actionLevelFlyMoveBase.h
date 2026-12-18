#pragma once

#include "Game/Actor/actFlyHeightMinChecker.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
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
    /// Chases @a speed towards @a target_speed. @a front_dir and @a target_dir are the direction
    /// the action faces and the direction towards its target.
    virtual void updateMoveSpeed(f32 target_speed, ksys::VFRValue* speed,
                                 const sead::Vector3f& front_dir, const sead::Vector3f& target_dir);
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

    // The members below are not used by any decompiled function yet, so only the ones that
    // LevelFlyMoveBase's constructor initialises are modelled; their names follow their offsets.
    ksys::VFRValue _a8;                                    // 0xa8
    ksys::VFRValue _b4;                                    // 0xb4
    u64 _c0 = 0;                                           // 0xc0
    u8 _c8[0x10] = {};                                     // 0xc8
    u8 _d8[0x24];                                          // 0xd8
    ksys::VFRValue _fc;                                    // 0xfc
    u64 _108 = 0;                                          // 0x108
    ksys::act::CCAccessor mCCAccessor;                     // 0x110
    uking::act::FlyHeightMinChecker mFlyHeightMinChecker;  // 0x118
};
KSYS_CHECK_SIZE_NX150(LevelFlyMoveBase, 0x138);

}  // namespace uking::action
