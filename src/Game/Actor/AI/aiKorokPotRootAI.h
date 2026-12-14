#pragma once

#include <math/seadMatrix.h>

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class KorokPotRootAI : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(KorokPotRootAI, ksys::act::ai::Ai)
public:
    explicit KorokPotRootAI(const InitArg& arg);
    ~KorokPotRootAI() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const float* mCrayLaunchSpeedRate_s{};
    // static_param at offset 0x40
    const float* mCrayLaunchAngularSpeed_s{};
    // map_unit_param at offset 0x48
    const float* mCrayLaunchSpeed_m{};
    // map_unit_param at offset 0x50
    const bool* mIsCrayShot_m{};

    /// Position the pot is teleported back to once the launch timer has elapsed.
    /* 0x58 */ sead::Matrix34f mHomeMtx = sead::Matrix34f::ident;
    /// Set while the pot is waiting to be launched, i.e. while the launch timer is running.
    /* 0x88 */ bool mIsLaunching = true;
    /// Set when the pot took damage that does not warrant emitting the basic signal.
    /* 0x89 */ bool mIsHit = false;
    /* 0x8c */ f32 mLaunchTimer = 0.0f;
};
KSYS_CHECK_SIZE_NX150(KorokPotRootAI, 0x90);

}  // namespace uking::ai
