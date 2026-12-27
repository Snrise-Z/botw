#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"

namespace uking::action {

class AnmUpDownMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(AnmUpDownMove, ksys::act::ai::Action)
public:
    explicit AnmUpDownMove(const InitArg& arg);
    ~AnmUpDownMove() override;

    bool isFinished() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x28
    const float* mRotReduceRatio_s{};
    // static_param at offset 0x30
    const float* mAccRatio_s{};
    // static_param at offset 0x38
    sead::SafeString mASName_s{};

    /* 0x48 */ f32 mTargetSpeedY{};
    /* 0x4c */ f32 mAccelerationY{};
    /* 0x50 */ f32 mTargetHeight{};
    /* 0x54 */ ksys::act::CCAccessor mCCAccessor;
};
KSYS_CHECK_SIZE_NX150(AnmUpDownMove, 0x60);

}  // namespace uking::action
