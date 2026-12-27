#pragma once

#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "Game/Actor/actActorFrameCounter.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::act {
class NavSearchControl;
}

namespace uking::ai {

class EnemyBaseFindPlayer : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyBaseFindPlayer, ksys::act::ai::Ai)
public:
    explicit EnemyBaseFindPlayer(const InitArg& arg);
    ~EnemyBaseFindPlayer() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    virtual f32 getAttackRange() const;
    virtual bool canAttackTarget() const;
    virtual bool isTargetReachable(bool include_weapon_range) const;
    virtual bool isNoticePosReachableMaybe() const;
    virtual bool isOnImpassableGround() const;
    virtual bool canReachPos(const sead::Vector3f* pos, bool include_weapon_range) const;
    virtual void changeToBattle();
    virtual void changeToSwiftAttack();
    virtual bool isTargetStateLost(s32 state) const;
    virtual bool shouldEnd() const;
    virtual void updateChildTargetPos();
    virtual bool isThreatening() const;
    virtual bool canThreaten() const;
    virtual void updateLookAtTarget();
    virtual bool tryChangeChildInNotice();
    virtual bool tryChangeChildInNoticeFallback();
    virtual bool tryChangeChildInSurpriseAttack();
    /// Returns whether the child that handles the battle state was changed.
    virtual bool tryChangeChildInBattle();
    virtual bool tryChangeChildInThreaten();

protected:
    void calc_() override;
    void resetLostTimer();
    void changeToNotice();

    // static_param at offset 0x38
    const int* mSurpriseAttackPer_s{};
    // static_param at offset 0x40
    const int* mWeaponIdx_s{};
    // static_param at offset 0x48
    const int* mLostTimer_s{};
    // static_param at offset 0x50
    const int* mSurpriseAttackTime_s{};
    // static_param at offset 0x58
    const int* mSurpriseAttackTimeRand_s{};
    // static_param at offset 0x60
    const int* mRerouteTimeMin_s{};
    // static_param at offset 0x68
    const int* mRerouteTimeMax_s{};
    // static_param at offset 0x70
    const int* mRestreintTime_s{};
    // static_param at offset 0x78
    const int* mRetTiredFromTime_s{};
    // static_param at offset 0x80
    const float* mSurpriseAttackRange_s{};
    // static_param at offset 0x88
    const float* mAttackRange_s{};
    // static_param at offset 0x90
    const float* mAttackVMin_s{};
    // static_param at offset 0x98
    const float* mAttackVMax_s{};
    // static_param at offset 0xa0
    const float* mSwiftAttackVMin_s{};
    // static_param at offset 0xa8
    const float* mSwiftAttackVMax_s{};
    // static_param at offset 0xb0
    const float* mRestreintTiredDist_s{};
    // static_param at offset 0xb8
    const float* mForceFirstAttackDist_s{};
    // static_param at offset 0xc0
    const float* mRetForceFirstAttackDist_s{};
    // static_param at offset 0xc8
    const float* mPathTooLongDist_s{};
    // static_param at offset 0xd0
    const float* mNoSearchFromTiredDist_s{};
    // aitree_variable at offset 0xd8
    bool* mIsTryingReturnRestreint_a{};

    /* 0xe0 */ f32 mSurpriseAttackTimer{};
    /* 0xe4 */ f32 mRerouteTimer{};
    /* 0xe8 */ sead::BitFlag32 mFindFlags;
    /* 0xf0 */ uking::act::NavSearchControl* mNavSearchControl{};
    /* 0xf8 */ f32 mThreatenNavTimer{};
    /* 0xfc */ s32 mThreatenNavTimeMin{};
    /* 0x100 */ s32 mThreatenNavTimeMax{};
    /* 0x108 */ ActorFrameCounter mLostTimer{mActor};
    /* 0x118 */ s32 mLostTimeMin{};
    /* 0x11c */ s32 mLostTimeMax{};
    /* 0x120 */ f32 mReachableTimer{};
    /* 0x124 */ s32 mReachableTimeMin{};
    /* 0x128 */ s32 mReachableTimeMax{};
    /* 0x12c */ f32 mRestreintTimer{};
    /* 0x130 */ sead::Vector3f mLastThreatenTargetPos{-100000.0f, 0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(EnemyBaseFindPlayer, 0x140);

}  // namespace uking::ai
