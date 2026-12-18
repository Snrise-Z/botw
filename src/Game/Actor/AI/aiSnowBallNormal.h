#pragma once

#include "Game/Actor/AI/aiFixableLiftable.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SnowBallNormal : public FixableLiftable {
    SEAD_RTTI_OVERRIDE(SnowBallNormal, FixableLiftable)
public:
    explicit SnowBallNormal(const InitArg& arg);
    ~SnowBallNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void resetLiftState() override;
    void updateScale() override;

    // static_param at offset 0xe0
    const float* mScaleRate_s{};
    // static_param at offset 0xe8
    const float* mScaleMax_s{};
    // static_param at offset 0xf0
    const float* mCarryScaleLimit_s{};
    // static_param at offset 0xf8
    const float* mSendSignalLinearVelTh_s{};
    // static_param at offset 0x100
    const float* mSendSignalScaleTh_s{};
    // static_param at offset 0x108
    const float* mScaleMin_s{};
    // static_param at offset 0x110
    const float* mDeleteUnderWaterDepth_s{};
    // static_param at offset 0x118
    const float* mMaxImpulseMassRate_s{};
    // static_param at offset 0x120
    const float* mAttReturnOnOffset_s{};
    // static_param at offset 0x128
    const float* mScaleIncreaseDistance_s{};
    // static_param at offset 0x130
    const float* mItemDropSetScaleOffset_s{};
    // static_param at offset 0x138
    const float* mItemDropDeleteScaleOffset_s{};
    // static_param at offset 0x140
    const float* mMinImpulseRatio_s{};

    /// The actor's position on the previous frame; the snowball grows by the distance it has
    /// rolled since then.
    // 0x148
    sead::Vector3f mPrevPos{0.0f, -100.0f, 0.0f};
    /// The rigid body's mass divided by the cube of the actor's scale when the lift state was
    /// reset; used to derive the impulse threshold scale while the snowball is shrinking.
    // 0x154
    f32 mBaseMass{1.0f};
    /// Half of the bounding radius of the actor dropped by the first entry of the first drop
    /// table, or 0 if there is no such entry.
    // 0x158
    f32 mDropItemHalfSize{};
    /// Set once the snowball has grown enough for its drops to no longer be suppressed.
    // 0x15c
    bool mDropsEnabled{};
};
KSYS_CHECK_SIZE_NX150(SnowBallNormal, 0x160);

}  // namespace uking::ai
