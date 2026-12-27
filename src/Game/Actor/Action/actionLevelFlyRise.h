#pragma once

#include <math/seadMatrix.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class LevelFlyRise : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(LevelFlyRise, ksys::act::ai::Action)
public:
    explicit LevelFlyRise(const InitArg& arg);
    ~LevelFlyRise() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mHeight_s{};
    // static_param at offset 0x28
    const float* mSpeed_s{};
    // static_param at offset 0x30
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x38
    const float* mRotRatio_s{};
    // static_param at offset 0x40
    sead::SafeString mASName_s{};

    /* 0x50 */ ksys::VFRValue mVerticalSpeed;
    /* 0x5c */ sead::Matrix33f mRotation;
    /* 0x80 */ sead::Vector3f mStartPos;
    /* 0x8c */ ksys::Timer mStuckTimer{};
    /* 0x98 */ f32 mLastHeight{};
    /* 0x9c */ ksys::act::CCAccessor mCCAccessor;
};
KSYS_CHECK_SIZE_NX150(LevelFlyRise, 0xa8);

}  // namespace uking::action
