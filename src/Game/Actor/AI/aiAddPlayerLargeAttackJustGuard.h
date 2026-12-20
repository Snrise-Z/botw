#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AddPlayerLargeAttackJustGuard : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AddPlayerLargeAttackJustGuard, ksys::act::ai::Ai)
public:
    explicit AddPlayerLargeAttackJustGuard(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool isChangeable() const override;

protected:
};
KSYS_CHECK_SIZE_NX150(AddPlayerLargeAttackJustGuard, 0x38);

}  // namespace uking::ai
