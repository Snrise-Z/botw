#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GanonBeastWait : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GanonBeastWait, ksys::act::ai::Ai)
public:
    explicit GanonBeastWait(const InitArg& arg);
    ~GanonBeastWait() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    /// Returns whether the four-footed beast's weak point is currently exposed.
    virtual bool isWeakPointAppearMode() const;

protected:
    // aitree_variable at offset 0x38
    bool* mIsWeakPointAppearMode_a{};
    /// Weak point appear mode seen when the wait state was entered; a change to it makes the AI
    /// switch to the expose/return child.
    // 0x40
    bool mPrevIsWeakPointAppearMode{};
    /// Set to keep the AI from reacting to weak point appear mode changes (never set by the
    /// decompiled code yet).
    // 0x41
    bool mIsWeakPointModeChangeSuspended{};
};
KSYS_CHECK_SIZE_NX150(GanonBeastWait, 0x48);

}  // namespace uking::ai
