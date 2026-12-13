#pragma once

#include "Game/Actor/AI/aiMessageSenderFortressChatEnd.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

class EnemyFortressChat : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyFortressChat, ksys::act::ai::Ai)
public:
    explicit EnemyFortressChat(const InitArg& arg);
    ~EnemyFortressChat() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void changeToCallOut();
    void changeToTurnAround() {
        ksys::act::ai::InlineParamPack pack;
        pack.addActor(mTargetLink, "TargetActor", -1);
        changeChild("向き直り", &pack);
    }
    void changeToTalk() {
        ksys::act::ai::InlineParamPack pack;
        pack.addActor(mTargetLink, "TargetActor", -1);
        changeChild("会話", &pack);
    }

    // static_param at offset 0x38
    const float* mNextPer_s{};
    // aitree_variable at offset 0x40
    void* mRegistedActorUnit_a{};
    // 0x48: the actor this AI is currently calling out to.
    ksys::act::BaseProcLink mTargetLink;
    // 0x58
    MessageSenderFortressChatEnd mMessageSender;
};
KSYS_CHECK_SIZE_NX150(EnemyFortressChat, 0x88);

}  // namespace uking::ai
