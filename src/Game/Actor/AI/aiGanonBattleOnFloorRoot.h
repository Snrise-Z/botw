#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class GanonBattleOnFloorRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GanonBattleOnFloorRoot, ksys::act::ai::Ai)
public:
    explicit GanonBattleOnFloorRoot(const InitArg& arg);
    ~GanonBattleOnFloorRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isFinished() const override;
    void calc_() override;

protected:
    /// Switches to the child that should attack next. @a is_counter makes the attack a counter
    /// attack against the player.
    void selectAndChangeToBattleChild(bool is_counter);

    // static_param at offset 0x38
    const float* mFarAttackDist_s{};
    // dynamic_param at offset 0x40
    bool* mIsNoWait_d{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mTargetPos_d{};
    // 0x50
    /// Time the boss has left to stay on the floor; once it runs out the boss moves on to the
    /// state transition that takes it onto the wall.
    ksys::Timer mFloorTimer;
    // 0x5c
    /// Whether the previous attack child was the far (beam) attack.
    bool mIsPrevBeam = false;
};

KSYS_CHECK_SIZE_NX150(GanonBattleOnFloorRoot, 0x60);

}  // namespace uking::ai
