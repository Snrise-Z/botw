#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class StunBossReaction : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(StunBossReaction, ksys::act::ai::Ai)
public:
    explicit StunBossReaction(const InitArg& arg);
    ~StunBossReaction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override;

protected:
    void calc_() override;
};
KSYS_CHECK_SIZE_NX150(StunBossReaction, 0x38);

}  // namespace uking::ai
