#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Thread/MessageTransceiverTxOnly.h"

namespace uking::ai {

/// AI of the sand seal that leads the player through the Gerudo desert.
class ZokuchoSunazarashi : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ZokuchoSunazarashi, ksys::act::ai::Ai)
public:
    explicit ZokuchoSunazarashi(const InitArg& arg);
    ~ZokuchoSunazarashi() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Makes the "停止" child stop the seal and informs the leader NPC about it.
    virtual void changeToStopState();
    /// Makes the "待機" child wait and informs the leader NPC about it.
    virtual void changeToWaitState();
    /// Makes the seal move towards @a goal, or updates its nav mesh goal, while it is
    /// following the player.
    virtual void updateMoveToTargetMaybe(f32 dist, const sead::Vector3f& goal);

    /// Runs the follow-the-player logic: keeps the seal at a distance from the actor it should
    /// lead the player to and switches between the moving, stopping and waiting states.
    void updateFollowPlayer();

    // static_param at offset 0x38
    const float* mPlayerLostDis_s{};
    // static_param at offset 0x40
    const float* mLeadPlayerAngle_s{};
    // static_param at offset 0x48
    const float* mMoveTargetDist_s{};
    // static_param at offset 0x50
    const float* mStopMoveDist_s{};
    // static_param at offset 0x58
    const float* mStayAwayDist_s{};
    // 0x60
    ksys::act::BaseProcHandle mProcHandle;
    // 0x70
    ksys::act::BaseProcLink mLeaderLink;
    // 0x80
    ksys::act::BaseProcLink mTargetLink;
    // 0x90
    bool mIsFollowing{};
    // 0x91
    bool mSentFacingForwardMessage{};
    // 0x92
    bool mSentFacingBackwardMessage{};
    /// Position the seal moves towards while it is following the player.
    // 0x94
    sead::Vector3f mFollowTargetPos = sead::Vector3f::zero;
    /// Time the seal keeps following without a valid target.
    // 0xa0
    ksys::Timer mFollowTimer;
    // 0xb0
    ksys::MessageTransceiverTxOnly mMessageTransceiver;
};
KSYS_CHECK_SIZE_NX150(ZokuchoSunazarashi, 0x100);

}  // namespace uking::ai
