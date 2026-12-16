#pragma once

#include "Game/Actor/AI/aiGanonFlameBall.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

/// Payload of the message that tells a flame ball to attach itself to another actor. The sender
/// is not decompiled yet, so only the fields read by receivers are modeled.
struct BindParam {
    /* 0x00 */ u8 _0[0xc];
    /* 0x0c */ sead::Vector3f mRotOffset;
    /* 0x18 */ u8 _18[0x18];
    /* 0x30 */ sead::SafeString mNodeName;
};
KSYS_CHECK_SIZE_NX150(BindParam, 0x40);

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
    void addAttackRigidBodyToWorld() override;

protected:
    void calc_() override;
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
    // 0x1c0, computed in enter_
    f32 mMoveSpeed;
    // 0x1c4, countdown timer used while the launch child action is active
    ksys::Timer mFireTimer;
};

}  // namespace uking::ai
