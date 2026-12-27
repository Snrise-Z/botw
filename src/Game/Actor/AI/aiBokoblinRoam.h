#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class BokoblinRoam : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(BokoblinRoam, ksys::act::ai::Ai)
public:
    explicit BokoblinRoam(const InitArg& arg);
    ~BokoblinRoam() override;

    bool isChangeable() const override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    enum class MoveResult {
        Moving,
        TurnTowardCenter,
        Blocked,
    };

    void calc_() override;
    bool isPlayerBehindWithinRange() const;
    void changeToSearchChild();
    MoveResult changeToMoveChild(bool skip_checks);
    bool isObstacleAhead() const;
    void changeToTurnChild();
    void changeToRotateChild(bool toward_center);

    // static_param at offset 0x38
    const int* mFreeIntervalMin_s{};
    // static_param at offset 0x40
    const int* mFreeIntervalMax_s{};
    // static_param at offset 0x48
    const int* mFreePer_s{};
    // static_param at offset 0x50
    const int* mMoveIntervalMin_s{};
    // static_param at offset 0x58
    const int* mMoveIntervalMax_s{};
    // static_param at offset 0x60
    const int* mNoMoveTime_s{};
    // static_param at offset 0x68
    const int* mNoSpAttackMoveTime_s{};
    // static_param at offset 0x70
    const int* mSpAttackServiceTime_s{};
    // static_param at offset 0x78
    const float* mTerritory_s{};
    // static_param at offset 0x80
    const float* mTargetDistMin_s{};
    // static_param at offset 0x88
    const float* mTargetDistMax_s{};
    // static_param at offset 0x90
    const float* mSpAttackServiceDist_s{};
    // static_param at offset 0x98
    const float* mSpAttackServiceAngle_s{};
    // dynamic_param at offset 0xa0
    sead::Vector3f* mCentralPos_d{};
    // static_param at offset 0xa8
    const float* mTurnCheckDist_s{};
    // static_param at offset 0xb0
    const float* mTurnCheckHeight_s{};

    /* 0xb8 */ f32 mSpAttackServiceTime{};
    /* 0xbc */ s32 mSpAttackServiceTimeMin{};
    /* 0xc0 */ s32 mSpAttackServiceTimeMax{};
    /* 0xc4 */ ksys::Timer mMoveTimer;
    /* 0xd0 */ ksys::Timer mFreeTimer;
    /* 0xdc */ bool mPauseFreeTimer{};
    /* 0xdd */ bool mHasTurned{};
};
KSYS_CHECK_SIZE_NX150(BokoblinRoam, 0xe0);

}  // namespace uking::ai
