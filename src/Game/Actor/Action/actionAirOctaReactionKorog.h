#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class AirOctaReactionKorog : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(AirOctaReactionKorog, ksys::act::ai::Action)
public:
    explicit AirOctaReactionKorog(const InitArg& arg);
    ~AirOctaReactionKorog() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Applies an impulse that pushes the actor away from the damage source.
    void applyPushImpulse();

    // static_param at offset 0x20
    const int* mEndState_s{};
    // static_param at offset 0x28
    const float* mSpeed_s{};
    // static_param at offset 0x30
    sead::SafeString mAS_s{};
    /// Opposite of the direction the actor is pushed in; applyPushImpulse() negates it before
    /// applying the impulse.
    sead::Vector3f mPushDir = sead::Vector3f::zero;  // 0x40
    sead::Matrix33f mRotation;                       // 0x4c
};
KSYS_CHECK_SIZE_NX150(AirOctaReactionKorog, 0x70);

}  // namespace uking::action
