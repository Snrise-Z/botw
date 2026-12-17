#pragma once

#include <math/seadVector.h>
#include "Game/Actor/AI/aiMessageSenderBossBattleRoomRotate.h"
#include "Game/Actor/AI/aiPriestBoss.h"
#include "Game/Actor/System/actMessageReceiverBossBattleRoomRotate.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

/// Drives the giant boss while it is knocked down: it falls to the ground, lies there for the
/// duration of the "down" animation and then either recovers or finishes.
class PriestBossGiantDownSeq : public PriestBoss {
    SEAD_RTTI_OVERRIDE(PriestBossGiantDownSeq, PriestBoss)
public:
    explicit PriestBossGiantDownSeq(const InitArg& arg);
    ~PriestBossGiantDownSeq() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    bool handleAck_(const ksys::MessageAck& ack) override;

    /// Replies to the boss battle room once it has finished rotating: the receiver is cleared and
    /// the "rotation done" command is sent back to the boss.
    void replyRoomRotateDone();

    // static_param at offset 0x40
    const bool* mRecoverIfAlreadyDown_s{};
    // static_param at offset 0x48
    const bool* mIsUseRecover_s{};
    // static_param at offset 0x50
    sead::SafeString mHitGroundASName_s{};
    // aitree_variable at offset 0x60
    float* mKeepDistFromGround_a{};
    // aitree_variable at offset 0x68
    bool* mIsActive_a{};
    // aitree_variable at offset 0x70
    bool* mIsArrivedAtDestination_a{};
    // aitree_variable at offset 0x78
    sead::Vector3f* mDestinationPos_a{};

    /// Sends the "rotate the room" commands to the boss battle room.
    /* 0x80 */ MessageSenderBossBattleRoomRotate mRoomRotateSender;
    /// Receives the room rotate messages that the boss battle room sends to the boss parts.
    /* 0xb0 */ uking::act::MessageReceiverBossBattleRoomRotate mRoomRotateReceiver;
    /// Position of the actor when the sequence was entered; the boss returns here when it
    /// recovers.
    /* 0xf8 */ sead::Vector3f mStartPos{0, 0, 0};
    /// Set once the "rotate the room" message has been sent.
    /* 0x104 */ bool mHasSentMessage{};
    /// Set once the acknowledgement for that message has been received.
    /* 0x105 */ bool mReceivedAck{};
};
KSYS_CHECK_SIZE_NX150(PriestBossGiantDownSeq, 0x108);

}  // namespace uking::ai
