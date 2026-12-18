#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class EnemyWatchKeepingWait : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyWatchKeepingWait, ksys::act::ai::Ai)
public:
    explicit EnemyWatchKeepingWait(const InitArg& arg);
    ~EnemyWatchKeepingWait() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void changeToStandbyChild();

    // Never referenced by decompiled code yet.
    u8 _38[0x8];  // 0x38
    // static_param at offset 0x40
    const int* mIdleCheckMin_s{};
    // static_param at offset 0x48
    const int* mIdleCheckMax_s{};
    // static_param at offset 0x50
    const int* mIdlePer_s{};
    // map_unit_param at offset 0x58
    const float* mRotAngle_m{};
    // map_unit_param at offset 0x60
    const float* mWaitTime_m{};
    // Never referenced by decompiled code yet.
    u8 _68[0x18];  // 0x68
};
KSYS_CHECK_SIZE_NX150(EnemyWatchKeepingWait, 0x80);

}  // namespace uking::ai
