#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AnimMatrixDriven : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(AnimMatrixDriven, ksys::act::ai::Action)
public:
    explicit AnimMatrixDriven(const InitArg& arg);
    ~AnimMatrixDriven() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    int* mASSlot_d{};
    // dynamic_param at offset 0x28
    int* mSequenceBank_d{};
    // dynamic_param at offset 0x30
    float* mStartFrame_d{};
    // dynamic_param at offset 0x38
    bool* mIsIgnoreSame_d{};
    // dynamic_param at offset 0x40
    bool* mIsChangeable_d{};
    // dynamic_param at offset 0x48
    sead::SafeString mASName_d{};

    /// Whether enter_ attached the AS list to the "Root" bone and leave_ therefore has to detach
    /// it again.
    bool mIsBoneAttached{};  // 0x58
    /// Set by enter_ while the anim-driven matrix has not been applied to the actor yet, in which
    /// case calc_ has to warp the actor's physics to the matrix instead of moving it there.
    bool mNeedsWarp{};  // 0x59
};
KSYS_CHECK_SIZE_NX150(AnimMatrixDriven, 0x60);

}  // namespace uking::action
