#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PlayerCutJump : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PlayerCutJump, ksys::act::ai::Ai)
public:
    explicit PlayerCutJump(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

    bool isFinished() const override;
    bool isFailed() const override;
    bool isChangeable() const override;

protected:
    void calc_() override;
};
KSYS_CHECK_SIZE_NX150(PlayerCutJump, 0x38);

}  // namespace uking::ai
