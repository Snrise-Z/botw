#pragma once

#include "Game/Actor/AI/aiDomesticNormal.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class DogNormal : public DomesticNormal {
    SEAD_RTTI_OVERRIDE(DogNormal, DomesticNormal)
public:
    explicit DogNormal(const InitArg& arg);
    ~DogNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool isWandering() override;
    bool tryChangeToRoam() override;
    bool isInReactionChild() override;

    void changeToBefriend();
    bool isInInterruptibleChild() const;
    void changeToTurnAroundChild(const sead::Vector3f& pos, const sead::Vector3f& velocity);

    // static_param at offset 0x3a0
    const int* mNumFriendlyFoodForLeadTreasure_s{};
    // static_param at offset 0x3a8
    const float* mMaxFollowDist_s{};
    // static_param at offset 0x3b0
    const float* mMaxFollowFriendDecayRate_s{};
    // static_param at offset 0x3b8
    const float* mFoodFriendRate_s{};
    // static_param at offset 0x3c0
    const float* mFoodFriendDist_s{};
    // static_param at offset 0x3c8
    const float* mNearFriendRate_s{};
    // static_param at offset 0x3d0
    const float* mNearFriendDist_s{};
    // static_param at offset 0x3d8
    const float* mFarFriendDecayRate_s{};
    // static_param at offset 0x3e0
    const float* mFarFriendDist_s{};
    // static_param at offset 0x3e8
    const float* mFarFriendFriendlyDist_s{};
    // static_param at offset 0x3f0
    const float* mAttackFriendDecayRate_s{};
    // static_param at offset 0x3f8
    const float* mFriendTickRate_s{};
    // static_param at offset 0x400
    const float* mNoMoveFriendDecayRate_s{};
    // static_param at offset 0x408
    const float* mNoMoveThreshold_s{};
    // static_param at offset 0x410
    const float* mFramesKeepMaxFriendly_s{};
    // static_param at offset 0x418
    const float* mFramesStayAfterLead_s{};
    // static_param at offset 0x420
    const float* mAngleTurnToPlayer_s{};

    /* 0x428 */ ksys::Timer mFriendTickTimer{0.0f, 0.0f};
    /* 0x434 */ sead::Vector3f mPreviousPlayerPos{0.0f, 0.0f, 0.0f};
    /* 0x440 */ sead::Vector3f mPlayerPos{0.0f, 0.0f, 0.0f};
    /* 0x44c */ sead::Vector3f mTreasurePos{cNaN, cNaN, cNaN};
    /* 0x458 */ f32 mTreasureYaw{cNaN};
    /* 0x45c */ f32 mFriendship{};
    /* 0x460 */ s32 mNumFriendlyFood{};
    /* 0x464 */ sead::BitFlag16 mFriendFlags{};
};
KSYS_CHECK_SIZE_NX150(DogNormal, 0x468);

}  // namespace uking::ai
