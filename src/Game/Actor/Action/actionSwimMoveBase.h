#pragma once

#include <math/seadMatrix.h>

#include "Game/Actor/Action/actionWaterFloatBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class SwimMoveBase : public WaterFloatBase {
    SEAD_RTTI_OVERRIDE(SwimMoveBase, WaterFloatBase)
public:
    explicit SwimMoveBase(const InitArg& arg);
    ~SwimMoveBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x60
    const float* mSpeed_s{};
    // static_param at offset 0x68
    const float* mRotSpeed_s{};
    // static_param at offset 0x70
    const float* mFinRadius_s{};
    // static_param at offset 0x78
    const float* mFinRotate_s{};
    // static_param at offset 0x80
    const float* mBaseRotRatio_s{};
    // static_param at offset 0x88
    const int* mWeaponIdx_s{};
    // dynamic_param at offset 0x90
    sead::Vector3f* mTargetPos_d{};

    // 0x98
    ksys::VFRValue mSpeedVFR{};
    // 0xa4
    ksys::Timer mTimer{};
    // 0xb0
    sead::Matrix33f mRotationMtx;
    // 0xd4
    sead::Vector3f mTargetDir;
    // 0xe0
    f32 mMaxRotSpeed{};

    virtual void updateMoveSpeed(f32 targetSpeed, f32 speed, f32 maxSpeed, f32 floatDepth,
                                 f32 minSpeed);
};

// Clang folds an inline defaulted destructor into the base class's and then drops SwimMoveBase's
// own copy, which the original binary has. The translation unit that defines SwimMoveBase's key
// function expands the destructor out of line so the copy is emitted, while derived destructors
// still inline the default implementation.
#ifndef SWIM_MOVE_BASE_EMIT_OUT_OF_LINE_DTOR
inline SwimMoveBase::~SwimMoveBase() = default;
#endif

}  // namespace uking::action
