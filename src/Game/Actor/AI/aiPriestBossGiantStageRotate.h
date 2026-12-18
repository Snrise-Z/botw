#pragma once

#include <math/seadVector.h>
#include "Game/Actor/AI/aiMessageSenderBossBattleRoomRotate.h"
#include "Game/Actor/AI/aiMessageSenderPriestBossIronBallCtrl.h"
#include "Game/Actor/AI/aiMessageSenderPriestBossIronBallStateMaybe.h"
#include "Game/Actor/AI/aiPriestBoss.h"
#include "Game/Actor/System/actMessageReceiverBossBattleRoomRotate.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

/// Centre of the boss battle room, around which the giant rotates the stage. Set when the
/// battle area is set up.
extern sead::Vector3f sRoomRotateCenter;
/// Distance from the room centre at which the room rotate target is placed in the direction of
/// the enemy.
extern f32 sRoomRotateRadius;

/// Rotates the boss battle room to face the enemy by sending room rotate commands and waits for
/// the room to report that it is done.
class PriestBossGiantStageRotate : public PriestBoss {
    SEAD_RTTI_OVERRIDE(PriestBossGiantStageRotate, PriestBoss)
public:
    explicit PriestBossGiantStageRotate(const InitArg& arg);
    ~PriestBossGiantStageRotate() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    bool handleAck_(const ksys::MessageAck& ack) override;

    /// Sends the finish command that corresponds to the command the room reported, together with
    /// the iron ball state, and finishes the action.
    void sendFinishMessagesMaybe();
    /// Tells the room to start rotating, unless it has not been told to do so yet.
    void sendStartMessageMaybe();
    /// Tells the iron ball state child that the giant is leaving.
    void sendLeaveMessageMaybe();

    // static_param at offset 0x40
    const int* mSendCommand_s{};
    // static_param at offset 0x48
    const bool* mSendOnThrowASEvent_s{};
    // static_param at offset 0x50
    const bool* mIsUseStartAction_s{};

    /// Sends the room rotate commands to the boss battle room.
    /* 0x58 */ MessageSenderBossBattleRoomRotate mRoomRotateSender;
    /// Receives the room rotate command reports from the boss battle room.
    /* 0x88 */ uking::act::MessageReceiverBossBattleRoomRotate mRoomRotateReceiver;
    /// Target of the room rotation, i.e. the point the room is rotated towards.
    /* 0xd0 */ MessageSenderBossBattleRoomRotate::Rotation mRoomRotateTarget{};
    /// Sends iron ball control commands to the boss.
    /* 0xd8 */ MessageSenderPriestBossIronBallCtrl mIronBallCtrlSender;
    /// Sends the iron ball slot state to the boss's giant stage rotation child.
    /* 0x118 */ MessageSenderPriestBossIronBallStateMaybe mIronBallStateMaybeSender;
    /// Bit indices tracked in mMessageState. The first three are the start command the room
    /// was asked to run; the next three are set when the room reports that the command it was
    /// asked to run has been reached, which makes sendFinishMessagesMaybe send the finish
    /// command named by the enumerator; the last is set when a room rotate message is
    /// acknowledged. The enumerator values are bit indices, so FinishCommandN is bit N - 1.
    SEAD_ENUM(MessageState, RequestCommand0, RequestCommand1, RequestCommand2, FinishCommand4,
              FinishCommand5, FinishCommand6, LeaveAcknowledged)

    /// Bit field tracking which room rotate commands have been requested, reported or
    /// acknowledged.
    /* 0x140 */ u8 mMessageState{};
};
KSYS_CHECK_SIZE_NX150(PriestBossGiantStageRotate, 0x148);

}  // namespace uking::ai
