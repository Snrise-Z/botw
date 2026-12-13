#pragma once

#include <basis/seadTypes.h>
#include "Game/Actor/AI/aiAITreeVariableBase.h"

namespace uking {

/// Battle state that is shared between the AIs of the Divine Beast Vah Ruta "remains" boss.
class RemainsWaterBattleInfo : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(RemainsWaterBattleInfo, AITreeVariableBase)
public:
    RemainsWaterBattleInfo() = default;

    ~RemainsWaterBattleInfo() override {
        for (auto*& handle : mReadyBullets)
            handle = nullptr;
    }

    void reset() {
        for (auto*& handle : mReadyBullets)
            handle = nullptr;
        mIsPlayerInBattleArea = false;
        mIsPlayerNear = false;
        mIsPlayerInAreaBox = false;
        mIsBulletFireSuppressed = false;
        mShouldReleaseBullets = false;
        mBrokenWeakPointCount = 0;
        mBattleState = 0;
    }

    // 0x08: handles of the bullets that are ready to be fired
    void* mReadyBullets[5]{};
    // 0x30
    bool mIsPlayerInBattleArea{};
    // 0x31
    bool mIsPlayerNear{};
    // 0x32
    bool mIsPlayerInAreaBox{};
    // 0x33: set by RemainsWaterBattleRoot while bullets must not be fired (the player is on a
    // waterfall/dying, or the boss is running its first-shot timer)
    bool mIsBulletFireSuppressed{};
    // 0x34: set by RemainsWaterBattleRoot when the player leaves a special state; the bullet
    // controller then releases its bullets and ends chance time
    bool mShouldReleaseBullets{};
    // 0x38
    s32 mBrokenWeakPointCount{};
    // 0x3c
    s32 mBattleState{};
};
KSYS_CHECK_SIZE_NX150(RemainsWaterBattleInfo, 0x40);

}  // namespace uking
