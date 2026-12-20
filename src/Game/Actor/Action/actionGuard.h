#pragma once

#include <math/seadVector.h>

#include "Game/Actor/Action/actionKnockBackHitImpactForce.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class Guard : public KnockBackHitImpactForce {
    SEAD_RTTI_OVERRIDE(Guard, KnockBackHitImpactForce)
public:
    explicit Guard(const InitArg& arg);
    ~Guard() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;
    /// A guard can always be interrupted by another action.
    bool isChangeable() const override;

    /// Plays the animation sequence that reacts to the blocked hit.
    virtual void playGuardShockAS();

protected:
    void calc_() override;

    // static_param at offset 0x90
    const float* mRotSubsAngRate_s{};
    /// The direction the guard was hit from, computed by enter_.
    /* 0x98 */ sead::Vector3f mImpactDir{};
};
KSYS_CHECK_SIZE_NX150(Guard, 0xa8);

}  // namespace uking::action
