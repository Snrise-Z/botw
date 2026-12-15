#pragma once

#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include "Game/Actor/AI/aiMessageSenderPriestBossBananaMode.h"
#include "Game/Actor/AI/aiPriestBoss.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"

namespace uking::ai {

class PriestBossBananaMode : public PriestBoss {
    SEAD_RTTI_OVERRIDE(PriestBossBananaMode, PriestBoss)
public:
    explicit PriestBossBananaMode(const InitArg& arg);
    ~PriestBossBananaMode() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleAck_(const ksys::MessageAck& message) override;

    /// Tracks which banana mode commands have been sent to the actors the boss drives and whether
    /// the last one was acknowledged.
    SEAD_ENUM(MessageFlag, HasSentStartCommand, HasSentHealCommand, HasReceivedAck,
              HasSentReleaseCommand)

    /* 0x40 */ MessageSenderPriestBossBananaMode mMessageSender;
    /* 0x68 */ ksys::MesTransceiverId mDestTransceiverId{};
    // static_param at offset 0x80
    /* 0x80 */ const int* mHealAmount_s{};
    // static_param at offset 0x88
    /* 0x88 */ const float* mTimeUpFrames_s{};
    // aitree_variable at offset 0x90
    /* 0x90 */ bool* mReturnFromBananaMode_a{};
    /* 0x98 */ ksys::Timer mTimer{0.0f, 0.0f};
    /* 0xa4 */ sead::Vector3f mTargetPos;
    /* 0xb0 */ sead::BitFlag<u16> mMessageFlags{};

private:
    static constexpr u32 cMessageType = 0x080000d8;
};
KSYS_CHECK_SIZE_NX150(PriestBossBananaMode, 0xb8);

}  // namespace uking::ai
