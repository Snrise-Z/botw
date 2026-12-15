#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class TargetClimbSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(TargetClimbSelect, ksys::act::ai::Ai)
public:
    explicit TargetClimbSelect(const InitArg& arg);
    ~TargetClimbSelect() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

protected:
};
KSYS_CHECK_SIZE_NX150(TargetClimbSelect, 0x38);

}  // namespace uking::ai
