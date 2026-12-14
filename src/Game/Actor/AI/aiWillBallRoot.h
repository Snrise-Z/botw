#pragma once

#include "Game/Actor/AI/aiMessageReceiverBallOperateMaybe.h"
#include "Game/Actor/AI/aiMessageReceiverCallCancelMaybe.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class WillBallRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WillBallRoot, ksys::act::ai::Ai)
public:
    explicit WillBallRoot(const InitArg& arg);
    ~WillBallRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    /// Resets the call-cancel receiver and asks the current child to enter "念受信".
    void changeToPsychicReceive(s32 command, const sead::Vector3f& base_pos, s32 wait_time);

    // static_param at offset 0x38
    const int* mMagneLightningTime_s{};
    // static_param at offset 0x40
    const int* mMinimizedTime_s{};
    // static_param at offset 0x48
    const float* mImmidiateLightningXZ_s{};
    // static_param at offset 0x50
    const float* mImmidiateLightningY_s{};
    // static_param at offset 0x58
    const float* mImmidiateLightningXZTarget_s{};
    // static_param at offset 0x60
    const float* mImmidiateLightningYTarget_s{};
    // static_param at offset 0x68
    const float* mLightningTimeMinimizeDist_s{};
    // static_param at offset 0x70
    const bool* mIsExplode_s{};
    // map_unit_param at offset 0x78
    const int* mCount_m{};

    /// The actor that lightning is targeted at (the player by default, or the ball's owner).
    /* 0x80 */ ksys::act::BaseProcLink mTargetLink;
    /* 0x90 */ MessageReceiverBallOperateMaybe mBallOperateMaybe;
    // Not read by any decompiled function; only default-initialised.
    /* 0x118 */ s32 _118{};
    /* 0x120 */ MessageReceiverCallCancelMaybe mCallCancelMaybe;
    // Not read by any decompiled function; only default-initialised.
    /* 0x168 */ s32 _168{};
    // Not read by any decompiled function; left uninitialised like in the original.
    /* 0x16c */ s32 _16c;
    /// Counts down from mMagneLightningTime_s; when it reaches zero a lightning is called.
    /* 0x170 */ f32 mMagneLightningTime{};
    // Reset on enter but not read by any decompiled function.
    /* 0x174 */ bool _174{};
    // Not read by any decompiled function; only default-initialised.
    /* 0x175 */ bool _175{};
    /// Set while the lightning timer has been shortened because the target got close.
    /* 0x176 */ bool mIsMinimized{};
};
KSYS_CHECK_SIZE_NX150(WillBallRoot, 0x178);

}  // namespace uking::ai
