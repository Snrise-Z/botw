#pragma once

#include "Game/Actor/AI/aiGanonFlameBall.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SiteBossFlameBall : public GanonFlameBall {
    SEAD_RTTI_OVERRIDE(SiteBossFlameBall, GanonFlameBall)
public:
    explicit SiteBossFlameBall(const InitArg& arg);
    ~SiteBossFlameBall() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    sead::Vector3f getTransOffset() override;
    bool isForceDeleteRequested() override;
    bool shouldExplode() override;
    s32 getAtAttr() override;
    void addAttackRigidBodyToWorld(ksys::phys::RigidBody* body) override;

protected:
    void calc_() override;
    void calcHold() override;
    bool handleMessage_(const ksys::Message& message) override;

    // static_param at offset 0x180
    const int* mChemicalIndex_s{};
    // static_param at offset 0x188
    const int* mAtAttr_s{};
    // static_param at offset 0x190
    const float* mMoveSpeed_s{};
    // static_param at offset 0x198
    const float* mMoveOffset_s{};
    // static_param at offset 0x1a0
    const float* mCountOffset_s{};
    // static_param at offset 0x1a8
    const bool* mIsInfluence_s{};
    // map_unit_param at offset 0x1b0
    const int* mCount_m{};
    // map_unit_param at offset 0x1b8
    const sead::Vector3f* mPosOffset_m{};
    // 0x1c0, rotation angle accumulator; computed in enter_ and advanced by calcHold
    f32 mAngle{};
    // 0x1c4, countdown updated by calc_ through ksys::Timer::update
    f32 mFireTimer{};
    // 0x1c8, set by shouldExplode when a sensor attack is recorded
    bool mIsExploded{};
    // 0x1c9, set in enter_ and cleared by the first calc_; while set the ball is protected
    // from force deletes
    bool mIsHeld{};
};

}  // namespace uking::ai
