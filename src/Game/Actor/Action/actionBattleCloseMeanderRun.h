#pragma once

#include "Game/Actor/Action/actionBattleCloseMoveAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BattleCloseMeanderRun : public BattleCloseMoveAction {
    SEAD_RTTI_OVERRIDE(BattleCloseMeanderRun, BattleCloseMoveAction)
public:
    explicit BattleCloseMeanderRun(const InitArg& arg);
    ~BattleCloseMeanderRun() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;

    void calcAvoidNearbyActorsOffset(sead::Vector3f* offset) override;
    f32 getSpeed() const override;
    virtual void playRunAS();

    // static_param at offset 0xa8
    const float* mMeanderWidth_s{};
    // static_param at offset 0xb0
    const float* mMeanderSpeed_s{};
    // static_param at offset 0xb8
    const float* mJumpUpSpeedReduceRatio_s{};

    /* 0xc0 */ f32 mMeanderAngle{};
    /* 0xc4 */ f32 mMeanderSpeed{};
    /* 0xc8 */ f32 mRemainingTurnAngle{};
    /* 0xcc */ f32 mRunSpeed{};
    /* 0xd0 */ f32 mMeanderAcceleration{};
    /* 0xd4 */ sead::Vector3f mPathDirection{0.0f, 0.0f, 0.0f};
    /* 0xe0 */ sead::Vector3f mPathPosition{0.0f, 0.0f, 0.0f};
    /* 0xec */ sead::Vector3f mPathStart{0.0f, 0.0f, 0.0f};
    /* 0xf8 */ bool mChangingDirection{};
    /* 0xf9 */ bool mRestartAtHalfTurn{};
    /* 0xfa */ bool mMeandering{};
};
KSYS_CHECK_SIZE_NX150(BattleCloseMeanderRun, 0x100);

}  // namespace uking::action
