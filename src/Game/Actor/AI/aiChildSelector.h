#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ChildSelector : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ChildSelector, ksys::act::ai::Ai)
public:
    explicit ChildSelector(const InitArg& arg);
    ~ChildSelector() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Returns whether @a target, the actor connected to the one this AI belongs to, is a
    /// favourite target.
    virtual bool isFavoriteTarget(ksys::act::BaseProc* target);

    // static_param at offset 0x38
    const bool* mIsNoChildForceEnd_s{};
    // static_param at offset 0x40
    const bool* mIsCheckEveryFrame_s{};
};
KSYS_CHECK_SIZE_NX150(ChildSelector, 0x48);

}  // namespace uking::ai
