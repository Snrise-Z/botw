#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class BattleBgmRequestFinishTag : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(BattleBgmRequestFinishTag, ksys::act::ai::Ai)
public:
    explicit BattleBgmRequestFinishTag(const InitArg& arg);
    ~BattleBgmRequestFinishTag() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Value of the actor's basic signal when it was last checked.
    // 0x38
    bool mLastBasicSig{};
};
KSYS_CHECK_SIZE_NX150(BattleBgmRequestFinishTag, 0x40);

}  // namespace uking::ai
