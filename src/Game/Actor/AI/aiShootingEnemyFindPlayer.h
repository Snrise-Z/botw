#pragma once

#include "Game/Actor/AI/aiSimpleShootingEnemyFindPlayer.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class ShootingEnemyFindPlayer : public SimpleShootingEnemyFindPlayer {
    SEAD_RTTI_OVERRIDE(ShootingEnemyFindPlayer, SimpleShootingEnemyFindPlayer)
public:
    explicit ShootingEnemyFindPlayer(const InitArg& arg);
    ~ShootingEnemyFindPlayer() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isThreatening() const override;
    bool canThreaten() const override;

protected:
    void calc_() override;

private:
    bool canStartHideFromPlayer() const;
    void changeToHideChild();
    void changeToCannotHideChild();
    bool tryChangeToDangerAvoid();
    void changeToDangerAvoid();

    // static_param at offset 0x150
    const int* mReHideTime_s{};
    // static_param at offset 0x158
    const float* mExplosivesAvoidDist_s{};
    // static_param at offset 0x160
    const float* mExplosivesAvoidSpeed_s{};
    // static_param at offset 0x168
    const float* mExplosivesAvoidAng_s{};
    // static_param at offset 0x170
    const float* mHideStartDistMin_s{};
    // static_param at offset 0x178
    const float* mHideStartDistMax_s{};

    /* 0x180 */ ksys::act::BaseProcLink mDangerLink;
    /* 0x190 */ ksys::Timer mReHideTimer{0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(ShootingEnemyFindPlayer, 0x1a0);

}  // namespace uking::ai
