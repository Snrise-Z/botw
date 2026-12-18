#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/System/actAttentionBinder.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace ksys {
class Message;
}

namespace uking::action {

class NPCTebaApproachPlayer : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCTebaApproachPlayer, ksys::act::ai::Action)
public:
    /// Binder for the "RideRito" attention client used while the NPC approaches the player.
    class AttentionBinder : public uking::act::AttentionBinder {
    public:
        AttentionBinder() : uking::act::AttentionBinder(ksys::act::AttActionCode::RideRito) {}
        ~AttentionBinder() override;
    };

    explicit NPCTebaApproachPlayer(const InitArg& arg);
    ~NPCTebaApproachPlayer() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    // static_param at offset 0x20
    const int* mUpdateTargetFrame_s{};
    // static_param at offset 0x28
    const float* mPlayerMaxHeight_s{};
    // static_param at offset 0x30
    const float* mMaxMoveSpeed_s{};
    // static_param at offset 0x38
    const float* mTurnSpeed_s{};
    // static_param at offset 0x40
    const float* mTurnRadius_s{};
    // static_param at offset 0x48
    const float* mReduceMaxSpeedChasePlayer_s{};

    /// The position the NPC is currently heading to, refreshed while chasing the player.
    /* 0x50 */ sead::Vector3f mTargetPos;
    /// State that is cleared when the action is entered and when the actor is constructed.
    /* 0x5c */ u32 mState{};
    /// Speed that is handed to the character controller.
    /* 0x60 */ ksys::VFRValue mSpeedVFR;
    /// Countdown until the approach target is recomputed.
    /* 0x6c */ ksys::Timer mTimer;
    /// Rotation of the NPC; applied to its character controller.
    /* 0x78 */ sead::Matrix33f mRotation;
    /* 0xa0 */ AttentionBinder mAttentionBinder;
};
KSYS_CHECK_SIZE_NX150(NPCTebaApproachPlayer, 0xe0);

}  // namespace uking::action
