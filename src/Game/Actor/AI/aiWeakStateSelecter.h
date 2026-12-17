#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class WeakStateSelecter : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WeakStateSelecter, ksys::act::ai::Ai)
public:
    explicit WeakStateSelecter(const InitArg& arg);
    ~WeakStateSelecter() override;

    bool isFailed() const override;
    bool isFinished() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    virtual bool isCurrentChildChangeable();

    // static_param at offset 0x38
    const bool* mIsAlwaysUpdate_s{};
    // aitree_variable at offset 0x40
    bool* mIsWeakPointAppearMode_a{};
};
KSYS_CHECK_SIZE_NX150(WeakStateSelecter, 0x48);

}  // namespace uking::ai
