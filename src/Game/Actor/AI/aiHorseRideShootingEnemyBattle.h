#pragma once

#include "Game/Actor/AI/aiShootingEnemyBattle.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class HorseRideShootingEnemyBattle : public ShootingEnemyBattle {
    SEAD_RTTI_OVERRIDE(HorseRideShootingEnemyBattle, ShootingEnemyBattle)
public:
    explicit HorseRideShootingEnemyBattle(const InitArg& arg);
    ~HorseRideShootingEnemyBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

private:
    /// Saves the current child and switches to the "追跡指令" (track order) child.
    void changeToChaseOrderChild();
    /// Saves the current child and switches to the "減速指令" (slow order) child.
    void changeToSlowOrderChild();
    /// Switches back to the child that was active before an order was issued.
    void changeToSavedChild();

protected:
    // static_param at offset 0xc8
    const int* mTrackTime_s{};
    // static_param at offset 0xd0
    const int* mTrackTimeRand_s{};
    // static_param at offset 0xd8
    const int* mSlowTime_s{};
    // static_param at offset 0xe0
    const int* mSlowTimeRand_s{};
    // 0xe8
    ksys::Timer mTimer;
    // 0xf4: 0 when the track order is active, 1 when the slow order is active.
    s32 mOrderState{};
    // 0xf8
    u32 mSavedChildIdx{};
    // 0xfc
    s32 mTrackTimeRand{};
    // 0x100
    s32 mSlowTimeRand{};
};
KSYS_CHECK_SIZE_NX150(HorseRideShootingEnemyBattle, 0x108);

}  // namespace uking::ai
