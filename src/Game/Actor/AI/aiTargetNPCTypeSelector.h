#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class TargetNPCTypeSelector : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(TargetNPCTypeSelector, ksys::act::ai::Ai)
public:
    explicit TargetNPCTypeSelector(const InitArg& arg);
    ~TargetNPCTypeSelector() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool isChangeable() const override;
};
KSYS_CHECK_SIZE_NX150(TargetNPCTypeSelector, 0x38);

}  // namespace uking::ai
