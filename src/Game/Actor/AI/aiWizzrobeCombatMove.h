#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class WizzrobeCombatMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WizzrobeCombatMove, ksys::act::ai::Ai)
public:
    explicit WizzrobeCombatMove(const InitArg& arg);
    ~WizzrobeCombatMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFinished() const override;
    bool isChangeable() const override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mMoveCountMin_s{};
    // static_param at offset 0x40
    const int* mMoveCountMax_s{};
    // static_param at offset 0x48
    const float* mDistY_s{};
    // static_param at offset 0x50
    const float* mRetryLength_s{};
    // static_param at offset 0x58
    const float* mMaxDistXZ_s{};
    // static_param at offset 0x60
    const float* mMinDistXZ_s{};
    // static_param at offset 0x68
    const float* mEscapeLength_s{};
    // static_param at offset 0x70
    sead::SafeString mIgnoreHideActionASName_s{};
    // dynamic_param at offset 0x80
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x88
    sead::Vector3f* mAttPos_d{};
    // aitree_variable at offset 0x90
    bool* mIsWizzrobeInBattleAreaFlag_a{};
    /* 0x98 */ sead::Vector3f mMoveTarget;
    /* 0xa4 */ sead::Vector3f mMoveOffset;
    /* 0xb0 */ sead::Vector3f mStartPos{0.0f, 0.0f, 0.0f};
    /* 0xbc */ s32 mMoveCount{};
    /* 0xc0 */ s32 mNumMoves{};
    /* 0xc4 */ u32 mSavedLifeGageState{};
    /* 0xc8 */ bool mHidden{};
};
KSYS_CHECK_SIZE_NX150(WizzrobeCombatMove, 0xd0);

}  // namespace uking::ai
