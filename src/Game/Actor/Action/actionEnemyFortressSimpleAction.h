#pragma once

#include "Game/Actor/Action/actionForkTimer.h"
#include "Game/Actor/Action/actionMessageSenderFortressDance.h"
#include "Game/Actor/Action/actionMessageSenderSeqNext.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class EnemyFortressSimpleAction : public ForkTimer {
    SEAD_RTTI_OVERRIDE(EnemyFortressSimpleAction, ForkTimer)
public:
    explicit EnemyFortressSimpleAction(const InitArg& arg);
    ~EnemyFortressSimpleAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // 0x48: sender that makes the actors registered with this fortress' AI dance.
    MessageSenderFortressDance mFortressDanceSender;
    // 0x78: sender that tells the registered actors to move on to the next sequence.
    MessageSenderSeqNext mSeqNextSender;
    // static_param at offset 0x90
    const int* mNoRequestTime_s{};
    // aitree_variable at offset 0x98
    void* mRegistedActorUnit_a{};
};
KSYS_CHECK_SIZE_NX150(EnemyFortressSimpleAction, 0xa0);

}  // namespace uking::action
