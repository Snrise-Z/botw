#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DoubtItemSubTargetSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DoubtItemSubTargetSelect, ksys::act::ai::Ai)
public:
    explicit DoubtItemSubTargetSelect(const InitArg& arg);
    ~DoubtItemSubTargetSelect() override;

    bool isFinished() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Returns whether the currently selected child has failed.
    bool isCurrentChildFailed() const;
};
KSYS_CHECK_SIZE_NX150(DoubtItemSubTargetSelect, 0x38);

}  // namespace uking::ai
