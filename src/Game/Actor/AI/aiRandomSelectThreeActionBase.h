#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class RandomSelectThreeActionBase : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RandomSelectThreeActionBase, ksys::act::ai::Ai)
public:
    explicit RandomSelectThreeActionBase(const InitArg& arg);
    ~RandomSelectThreeActionBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

    /// @return the base weight of the corresponding action.
    virtual f32 getRateActionA() const { return 1.0; }
    virtual f32 getRateActionB() const { return 1.0; }
    virtual f32 getRateActionC() const { return 1.0; }

protected:
    void calc_() override;

    // static_param at offset 0x38
    const float* mCorrectRatioA_s{};
    // static_param at offset 0x40
    const float* mCorrectRatioB_s{};
    // static_param at offset 0x48
    const float* mCorrectRatioC_s{};
    /// How many times each action was skipped, used to bias the next selection.
    // 0x50
    s32 mNumSkippedActionA;
    // 0x54
    s32 mNumSkippedActionB;
    // 0x58
    s32 mNumSkippedActionC;
};
KSYS_CHECK_SIZE_NX150(RandomSelectThreeActionBase, 0x60);

}  // namespace uking::ai
