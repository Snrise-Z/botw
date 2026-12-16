#pragma once

#include "Game/Actor/AI/aiSeqTwoAction.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AssassinBossAttackSeq : public SeqTwoAction {
    SEAD_RTTI_OVERRIDE(AssassinBossAttackSeq, SeqTwoAction)
public:
    explicit AssassinBossAttackSeq(const InitArg& arg);
    ~AssassinBossAttackSeq() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    static bool areAllNumberedPartActorsAwake(ksys::act::Actor* actor,
                                              const sead::SafeString& name, s32 count);
};
KSYS_CHECK_SIZE_NX150(AssassinBossAttackSeq, 0x50);

}  // namespace uking::ai
