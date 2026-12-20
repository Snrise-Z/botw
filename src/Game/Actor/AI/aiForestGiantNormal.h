#pragma once

#include "Game/Actor/AI/aiEnemyNormal.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class ForestGiantNormal : public EnemyNormal {
    SEAD_RTTI_OVERRIDE(ForestGiantNormal, EnemyNormal)
public:
    explicit ForestGiantNormal(const InitArg& arg);
    ~ForestGiantNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    void changeToInitialState() override;
    bool isWaiting() override;
    void getNextStateOnChildEnd(NextState& out) override;
    bool overrideNextState(NextState& out) override;
    bool findTerrorSource(TargetInfo* target, NextState& next) override;

protected:
    // static_param at offset 0x3d0
    const float* mSleepingHearAwnRatio_s{};
    /// Set when the enemy area reports that this actor has left it; cleared once it is handled.
    /* 0x3d8 */ bool mIsOutsideArea{};
    /// Counts down while weapon slot 0 is unequipped and is reset to a random value while it is
    /// equipped. While it is positive, the actor in slot 0 is ignored as a terror source.
    /* 0x3dc */ f32 mIgnoreTerrorTimer{};
    // 0x3e0
    s32 mIgnoreTerrorTimerMin{};
    // 0x3e4
    s32 mIgnoreTerrorTimerMax{};
};
KSYS_CHECK_SIZE_NX150(ForestGiantNormal, 0x3e8);

}  // namespace uking::ai
