#pragma once

#include "Game/Actor/AI/aiRemainsWaterBattleInfo.h"
#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actActorTimer.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Event/evtResidentEvent.h"

namespace uking::ai {

class RemainsWaterBattleRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RemainsWaterBattleRoot, ksys::act::ai::Ai)
public:
    explicit RemainsWaterBattleRoot(const InitArg& arg);
    ~RemainsWaterBattleRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    /// Returns the shared battle state, or null if it has not been registered yet.
    uking::RemainsWaterBattleInfo* getBattleInfo() const {
        if (!mRemainsWaterBattleInfo_a)
            return nullptr;
        return sead::DynamicCast<uking::RemainsWaterBattleInfo>(
            *static_cast<uking::AITreeVariableBase**>(mRemainsWaterBattleInfo_a));
    }

    /// Picks the battle child that matches the battle state stored in the shared battle info.
    void selectBattleChild();
    /// Refreshes the flags that describe what the player is currently doing.
    void updatePlayerStateFlags();
    /// Sets the contact flag if one of the boss's colliding bodies belongs to the player.
    void checkPlayerContact();
    /// Switches to the "パオーン" child and suppresses bullet fire while it is active.
    void changeToTrumpetCryChild();

    // static_param at offset 0x38
    const float* mCallClearDemoTimer_s{};
    // static_param at offset 0x40
    const float* mAfterDamageTimer_s{};
    // static_param at offset 0x48
    const float* mAfterPaooonTimer_s{};
    // static_param at offset 0x50
    const float* mAfterHellTimer_s{};
    // static_param at offset 0x58
    const float* mFirstBulletTimer_s{};
    // aitree_variable at offset 0x60
    void* mRemainsWaterBattleInfo_a{};
    // 0x68
    ActorTimer mContactTimer{mActor, 0.0f, 0.0f};
    // 0x80
    ActorTimer mCallClearDemoTimer{mActor, 0.0f, 0.0f};
    // 0x98: while it is running the shared battle info suppresses bullet fire
    ActorTimer mBulletSuppressionTimer{mActor, 0.0f, 0.0f};
    // 0xb0: the player counts as touching the boss while it is above the player's height
    f32 mContactHeight{};
    // 0xb4
    bool mPlayerTouched{};
    // 0xb5
    bool mIsPlayerOnWaterfall{};
    // 0xb6
    bool mIsPlayerDying{};
    // 0xb7
    bool mPlayerRecovered{};
    // 0xb8
    bool mReleaseBulletsRequested{};
    // 0xb9
    bool mWeakPointBroken{};
    // 0xba
    bool mDamageSequenceRequested{};
    // 0xc0
    ksys::evt::ResidentEvent mResidentEvent;
};
KSYS_CHECK_SIZE_NX150(RemainsWaterBattleRoot, 0x290);

}  // namespace uking::ai
