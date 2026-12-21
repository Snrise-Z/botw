#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GanonBeastStairState : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GanonBeastStairState, ksys::act::ai::Ai)
public:
    explicit GanonBeastStairState(const InitArg& arg);
    ~GanonBeastStairState() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Current life phase (0-4) of the four-footed beast.
    // 0x38
    s32 mPhase{};
};
KSYS_CHECK_SIZE_NX150(GanonBeastStairState, 0x40);

}  // namespace uking::ai
