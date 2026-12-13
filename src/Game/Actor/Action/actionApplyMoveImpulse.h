#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ApplyMoveImpulse : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ApplyMoveImpulse, ksys::act::ai::Action)
public:
    explicit ApplyMoveImpulse(const InitArg& arg);
    ~ApplyMoveImpulse() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mFellImpRate_s{};
    // static_param at offset 0x28
    const float* mFellRotRate_s{};

    /// Whether the move impulse has already been applied while the player is on the actor.
    // 0x30
    bool mIsImpulseApplied = false;
    // 0x31: zero-initialised together with mIsImpulseApplied but never read by any decompiled
    // function; needed to keep the class size at its original value.
    u8 _31 = 0;
};
KSYS_CHECK_SIZE_NX150(ApplyMoveImpulse, 0x38);

}  // namespace uking::action
