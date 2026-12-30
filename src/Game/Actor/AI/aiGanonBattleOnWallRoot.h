#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class GanonBattleOnWallRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GanonBattleOnWallRoot, ksys::act::ai::Ai)
public:
    explicit GanonBattleOnWallRoot(const InitArg& arg);
    ~GanonBattleOnWallRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

private:
    void updateByFireBallPartState();
    void changeToStandby();
    void changeToRangedAttack();

protected:
    // static_param at offset 0x38
    const float* mGuardianActivateHP_s{};
    // dynamic_param at offset 0x40
    sead::Vector3f* mTargetPos_d{};

    sead::Vector3f mGravityDir;
    s32 mDamageCount = 0;
    s32 mRangedAttackCount = 0;
    s32 mPreviousLife = 0;
    ksys::Timer mWallTimer;
};
KSYS_CHECK_SIZE_NX150(GanonBattleOnWallRoot, 0x70);

}  // namespace uking::ai
