#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class InsectEscape : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(InsectEscape, ksys::act::ai::Ai)
public:
    explicit InsectEscape(const InitArg& arg);
    ~InsectEscape() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;

protected:
    /// Sets up the escape move child: computes the direction away from the target, derives a
    /// random escape position from it and passes both positions to the "移動" child.
    void changeToEscapeMoveChild();
    /// Derives an escape position from @a dir (the direction to move away from the target) and
    /// @a distance, clamped to the water surface, and stores it in mEscapeTargetPos.
    void calcEscapeTargetPos(const sead::Vector3f& dir, f32 distance);

    // static_param at offset 0x38
    const float* mRunAwayDistanceMax_s{};
    // static_param at offset 0x40
    const float* mRunAwayDistanceMin_s{};
    // static_param at offset 0x48
    const float* mRunAwayHeightOffset_s{};
    // static_param at offset 0x50
    const float* mAllowRandAngleVertical_s{};
    // static_param at offset 0x58
    const float* mAllowRandAngleHorizontal_s{};
    // static_param at offset 0x60
    const bool* mInWater_s{};
    // dynamic_param at offset 0x68
    sead::Vector3f* mTargetPos_d{};
    // 0x70
    sead::Vector3f mMoveAwayFromPos;
    // 0x7c
    sead::Vector3f mEscapeTargetPos;
};

}  // namespace uking::ai
