#pragma once

#include "Game/Actor/Action/actionGanonThrowFireBall.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class GanonThrowMultiIce : public GanonThrowFireBall {
    SEAD_RTTI_OVERRIDE(GanonThrowMultiIce, GanonThrowFireBall)
public:
    explicit GanonThrowMultiIce(const InitArg& arg);
    ~GanonThrowMultiIce() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    const sead::SafeString& getBallActorName(s32 index) const override;
    void getBallSpawnOffset(sead::Vector3f* out, s32 index) const override;

protected:
    void calc_() override;

    // static_param at offset 0xd0
    const int* mThrowNumAtSameTiming_s{};
    // dynamic_param at offset 0xd8
    sead::SafeString mThrowPartsName1_d{};
    // dynamic_param at offset 0xe8
    sead::SafeString mThrowPartsName2_d{};
    // dynamic_param at offset 0xf8
    sead::SafeString mThrowPartsName3_d{};
    // dynamic_param at offset 0x108
    sead::SafeString mThrowPartsName4_d{};
    // dynamic_param at offset 0x118
    sead::SafeString mThrowPartsName5_d{};
    // dynamic_param at offset 0x128
    sead::SafeString mThrowPartsName6_d{};
    // dynamic_param at offset 0x138
    sead::SafeString mThrowPartsName7_d{};
    // dynamic_param at offset 0x148
    sead::SafeString mThrowPartsName8_d{};
    // 0x158: index of the parts actor to spawn next; starts at 1 and stops after 7
    s32 mNextPartsIndex = 0;
    // 0x15c: index the next thrown ball starts at; advanced by one per thrown ball
    s32 mNextBallIndex;
    // 0x160: set in enter_; the first calc_ after entering is skipped
    bool mJustEntered = false;
};

KSYS_CHECK_SIZE_NX150(GanonThrowMultiIce, 0x168);

}  // namespace uking::action
