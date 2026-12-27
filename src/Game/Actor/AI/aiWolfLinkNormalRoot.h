#pragma once

#include <container/seadSafeArray.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "Game/Actor/AI/aiMessageReceiverWolfLinkWarp.h"
#include "Game/Actor/System/actAttentionBinder.h"
#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::act {
class AwarenessInstance;
}

namespace ksys::res {
class GParamListObjectWolfLink;
}

namespace uking::act {
class WolfLink;
}

namespace uking::ai {

class WolfLinkNormalRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WolfLinkNormalRoot, ksys::act::ai::Ai)
public:
    /// Receiver for the messages of type 0 that are addressed to Wolf Link. Such messages carry no
    /// payload; only the sender is stored.
    class MessageReceiver : public uking::act::MessageReceiverLink {
    public:
        ~MessageReceiver() override;

        bool receive(const ksys::Message& message) override;
        void resetPayload() override;
    };
    KSYS_CHECK_SIZE_NX150(MessageReceiver, 0x38);

    explicit WolfLinkNormalRoot(const InitArg& arg);
    ~WolfLinkNormalRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    // static_param at offset 0x38
    const float* mShiekSensorLeadDistance_s{};
    // static_param at offset 0x40
    const float* mShiekSensorGoalTolerance_s{};
    // static_param at offset 0x48
    const float* mShiekSensorTargetFowardOffset_s{};
    // static_param at offset 0x50
    const float* mBattleAggressionRange_s{};
    // static_param at offset 0x58
    const float* mHowlAtEnemyRange_s{};
    // static_param at offset 0x60
    const float* mUtilityWantsToHunt_s{};
    // static_param at offset 0x68
    const float* mWarpToPlayerDistance_s{};

private:
    bool changeToFollow();

    act::WolfLink* mWolfLink{};
    const ksys::res::GParamListObjectWolfLink* mWolfLinkParam{};
    ksys::act::AwarenessInstance* mAwareness{};
    act::AttentionBinder mCommandCome{ksys::act::AttActionCode::CommandCome};
    act::AttentionBinder mCommandWait{ksys::act::AttActionCode::CommandWait};
    MessageReceiverWolfLinkWarp mWarpRequest;
    MessageReceiver mCall;
    sead::Vector3f mSensorTarget{0.0f, 0.0f, 0.0f};
    sead::Vector3f mFollowReferencePos{0.0f, 0.0f, 0.0f};
    sead::Vector3f mWolfPos{0.0f, 0.0f, 0.0f};
    sead::Vector3f mPlayerPos{0.0f, 0.0f, 0.0f};
    s32 mState{};
    s32 mStateAfterNotice = 4;
    s32 mPreviousState{};
    s32 mFollowState{};
    sead::BitFlag8 mSensorFlags;
    sead::BitFlag8 mLookAtFlags;
    sead::SafeArray<f32, 3> mUtility{};
    s32 mFollowRetryCount{};
};
KSYS_CHECK_SIZE_NX150(WolfLinkNormalRoot, 0x1d0);

}  // namespace uking::ai
