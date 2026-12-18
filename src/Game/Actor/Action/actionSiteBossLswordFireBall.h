#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class SiteBossLswordFireBall : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(SiteBossLswordFireBall, ksys::act::ai::Action)
public:
    explicit SiteBossLswordFireBall(const InitArg& arg);
    ~SiteBossLswordFireBall() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Spawns the fire ball parts actor at the "Weapon_L" bone of the boss.
    void spawnFireBallAtWeaponL();

    // static_param at offset 0x20
    const float* mAppearInterval_s{};
    // static_param at offset 0x28
    const float* mBallAppearOffset_s{};
    // static_param at offset 0x30
    const float* mFireBallScale_s{};
    // static_param at offset 0x38
    const bool* mIsShowChildDevice_s{};
    // static_param at offset 0x40
    sead::SafeString mWaitASName_s{};
    // dynamic_param at offset 0x50
    sead::SafeString mPartsName_d{};
    // 0x60: set once the fire ball has been spawned so that it is only spawned once
    bool mHasSpawned{};
    // 0x64
    ksys::Timer mTimer;
};

KSYS_CHECK_SIZE_NX150(SiteBossLswordFireBall, 0x70);

}  // namespace uking::action
