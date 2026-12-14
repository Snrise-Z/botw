#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class RandomSelectTwoActionBase : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RandomSelectTwoActionBase, ksys::act::ai::Ai)
public:
    explicit RandomSelectTwoActionBase(const InitArg& arg);
    ~RandomSelectTwoActionBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

    /// @return the base rate of action A.
    virtual s32 getActionARate() const { return 0; }
    virtual void changeToActionA(ksys::act::ai::InlineParamPack* params);
    virtual void changeToActionB(ksys::act::ai::InlineParamPack* params);

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mCorrectRateToA_s{};
    // static_param at offset 0x40
    const int* mCorrectRateToB_s{};
    /// Positive when action A was picked recently, negative when action B was.
    // 0x48
    s32 mCountAction{};
};
KSYS_CHECK_SIZE_NX150(RandomSelectTwoActionBase, 0x50);

}  // namespace uking::ai
