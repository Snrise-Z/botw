#pragma once

#include "Game/Actor/AI/aiEnemyNormal.h"

namespace uking::ai {

class HiddenOctarockNormal : public EnemyNormal {
    SEAD_RTTI_OVERRIDE(HiddenOctarockNormal, EnemyNormal)
public:
    explicit HiddenOctarockNormal(const InitArg& arg);
    ~HiddenOctarockNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;
    void calc_() override;
    void changeToInitialState() override;
    void changeToWait() override;
    void getNoticeResponse(NextState& out, s32 notice_type) override;
    s32 getNoticeType(s32 index) override;
    s32 getNumNoticeTypes() override;
    void getNextStateOnChildEnd(NextState& out) override;
    void getNextStateOnChildChangeable(NextState& out) override;

protected:
    void changeToWigReactionChild();

    // static_param at offset 0x3d0
    const float* mOptionHitReactionDelay_s{};
    // static_param at offset 0x3d8
    const bool* mIsSitDown_s{};
    // static_param at offset 0x3e0
    const bool* mIsHitGround_s{};
    // static_param at offset 0x3e8
    const bool* mIsReactionByWigHit_s{};
    // static_param at offset 0x3f0
    const bool* mIsHide_s{};
    // static_param at offset 0x3f8
    const bool* mIsIvalidateSight_s{};
    // static_param at offset 0x400
    const bool* mIsSealHearing_s{};
    // map_unit_param at offset 0x408
    const bool* mIsNearCreate_m{};

    /* 0x410 */ bool mWigReactionPending{};
    /* 0x414 */ f32 mWigReactionTimer{};
    /* 0x418 */ s32 mWigReactionDelayMin{};
    /* 0x41c */ s32 mWigReactionDelayMax{};
};
KSYS_CHECK_SIZE_NX150(HiddenOctarockNormal, 0x420);

}  // namespace uking::ai
