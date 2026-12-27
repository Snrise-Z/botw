#pragma once

#include "Game/Actor/AI/aiMessageSenderOpenDoor.h"
#include "Game/Actor/System/actAttentionBinder.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actSchedule.h"
#include "KingSystem/System/Timer.h"

namespace ksys::act {
class AwarenessSource;
}

namespace uking::act {
class NPC;
}

namespace uking::ai {

class NPCMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NPCMove, ksys::act::ai::Ai)
public:
    explicit NPCMove(const InitArg& arg);
    ~NPCMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    class AttentionBinder : public uking::act::AttentionBinder {
    public:
        AttentionBinder() : act::AttentionBinder(ksys::act::AttActionCode::Awake) {}
        ~AttentionBinder() override;
    };

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    bool handleAck_(const ksys::MessageAck& ack) override;

    // static_param at offset 0x38
    const float* mTerritoryRange_s{};
    // static_param at offset 0x40
    sead::SafeString mDestination_s{};
    // static_param at offset 0x50
    sead::SafeString mMoveEndASName_s{};

private:
    bool isSleepSchedule() const;
    f32 getAnchorSleepGetUpDirectionAngle();
    bool shouldRunToSleepInRain() const;
    bool isOutsideAnchorTerritory() const;
    bool checkWakeUpRequest();
    void changeForm(const sead::SafeString& form);
    void updateBedFlag();
    void applySleepForm();
    void resetMoveASNames();
    void applyMoveASKeys(bool rain_shelter);
    void changeToStandbyOrNearbyMove();
    bool findAnchorTransform(sead::Vector3f* pos, sead::Vector3f* rot, bool rain) const;
    bool applyWeatherASKeyString();
    void setTransformSnappedToGround();
    void setWakeUpAttention(bool enabled);
    void turnToPlayer();
    void changeToArrived(bool use_posture_wait, bool start_same_as);
    void changeToTransitionStandby(const sead::SafeString& as_name, bool keep_reaction);
    void changeToNextStateForDestination();
    bool isAtDestinationPoseWithPosture() const;
    void changeToWakeUp();
    void setWeaponHoldASKeyString(bool moving, bool rain_shelter);
    void changeToTurnAround(const sead::Vector3f& rotation);
    void changeToMoveOrRainShelterMove();
    void changeToNearbyMove();
    void setAwarenessMode(bool moving, bool rain_shelter);
    ksys::act::AwarenessSource* findDoorWithinOpenDistance();
    void changeToWander();

    /* 0x60 */ bool mHasRainDestination = false;
    /* 0x61 */ bool mReactingToApproach = false;
    /* 0x62 */ bool mTurnToPlayerRequested = false;
    /* 0x63 */ bool mPlayMoveEndOnApproach = false;
    /* 0x64 */ bool mIsRaining = false;
    /* 0x65 */ bool mOpenDoorAcknowledged = false;
    /* 0x66 */ bool mPendingMoveASUpdate = false;
    /* 0x67 */ bool mIsStrangeBeacon = false;
    /// Half the TurnRange in degrees, supplied by NPCStartTurnToPlayer.
    /* 0x68 */ f32 mTurnHalfAngle = 0.0f;
    /* 0x6c */ ksys::Timer mReturnAfterTalkTimer{0.0f, 0.0f};
    /* 0x78 */ ksys::Timer mDoorSearchDelay{0.0f, 0.0f};
    /// Snapshot of the schedule node taken when entering this AI.
    /* 0x88 */ ksys::act::Schedule::NodeParams mNodeParams;
    /* 0x230 */ sead::SafeString mMoveASName;
    /* 0x240 */ sead::SafeString mMoveRainASName;
    /* 0x250 */ sead::SafeString mWaitASName;
    /* 0x260 */ sead::SafeString mWaitRainASName;
    /* 0x270 */ sead::SafeString mTransitionStandbyASName;
    /* 0x280 */ sead::Vector3f mTransitionStandbyPos;
    /* 0x28c */ sead::Vector3f mDestinationPos;
    /* 0x298 */ sead::Vector3f mDestinationRot;
    /* 0x2a8 */ act::NPC* mNPC = nullptr;
    /// Constructed and reset separately from the door requester's link.
    /* 0x2b0 */ ksys::act::BaseProcLink mActorLink;
    /* 0x2c0 */ MessageSenderOpenDoor mOpenDoorSender;
    /* 0x2f0 */ AttentionBinder mAwakeBinder;
};
KSYS_CHECK_SIZE_NX150(NPCMove, 0x330);

}  // namespace uking::ai
