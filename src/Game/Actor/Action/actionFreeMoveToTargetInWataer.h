#pragma once

#include <limits>
#include "Game/Actor/Action/actionFreeMoveToTarget.h"

namespace uking::action {

class FreeMoveToTargetInWataer : public FreeMoveToTarget {
    SEAD_RTTI_OVERRIDE(FreeMoveToTargetInWataer, FreeMoveToTarget)
public:
    explicit FreeMoveToTargetInWataer(const InitArg& arg);
    ~FreeMoveToTargetInWataer() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool initMove(ksys::phys::CharacterController* cc) override;
    void calcMove(ksys::phys::CharacterController* cc) override;
    bool isMoveFinished() override;
    virtual void updateTargetPos();

    /* 0xcc */ sead::Vector3f mMoveTargetPos{0.0f, 0.0f, 0.0f};
    // static_param at offset 0xd8
    const float* mAllowMoveWaterDepth_s{};
    // static_param at offset 0xe0
    const float* mForceTurnLimitSpeedStream_s{};
    // static_param at offset 0xe8
    const bool* mIsForceTurnAgainstStream_s{};
    // static_param at offset 0xf0
    const bool* mForceUseFrontDir_s{};

    static constexpr f32 cNaN = std::numeric_limits<f32>::quiet_NaN();
    /* 0xf8 */ sead::Vector3f mFrontDir{cNaN, cNaN, cNaN};
};
KSYS_CHECK_SIZE_NX150(FreeMoveToTargetInWataer, 0x108);

}  // namespace uking::action
