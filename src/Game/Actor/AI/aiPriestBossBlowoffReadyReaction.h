#pragma once

#include "Game/Actor/AI/aiMessageSenderPriestBossIronBallCtrl.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PriestBossBlowoffReadyReaction : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PriestBossBlowoffReadyReaction, ksys::act::ai::Ai)
public:
    explicit PriestBossBlowoffReadyReaction(const InitArg& arg);
    ~PriestBossBlowoffReadyReaction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Resets the iron ball hit count and tells the entry actors to blow the iron ball away.
    void sendBlowoffMsgToEntryActors();

    // aitree_variable at offset 0x38
    void* mPriestBossMetaAIUnit_a{};
    // 0x40
    MessageSenderPriestBossIronBallCtrl mIronBallCtrlSender;
};
KSYS_CHECK_SIZE_NX150(PriestBossBlowoffReadyReaction, 0x80);

}  // namespace uking::ai
