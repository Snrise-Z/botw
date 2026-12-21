#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class MimicryResetCheck : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(MimicryResetCheck, ksys::act::ai::Ai)
public:
    explicit MimicryResetCheck(const InitArg& arg);
    ~MimicryResetCheck() override;

    bool isFailed() const override;
    bool isFinished() const override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const float* mResetRate_s{};
    // aitree_variable at offset 0x40
    int* mMimicryMaterial_a{};
    // aitree_variable at offset 0x48
    bool* mIsStartResetMimicry_a{};
    /// Ratio passed to applyMimicMaterialToModelAndWeapons. It is lerped back to zero with the
    /// rate given by the ResetRate parameter and reset to 1 once zero is reached.
    // 0x50
    f32 mMimicMaterialRatio{1.0f};
};
KSYS_CHECK_SIZE_NX150(MimicryResetCheck, 0x58);

}  // namespace uking::ai
