#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Physics/System/physRayCastForRequest.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class ChaseSound : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ChaseSound, ksys::act::ai::Ai)
public:
    explicit ChaseSound(const InitArg& arg);
    ~ChaseSound() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

protected:
    /// Picks the child that matches the current distance/LOS to the target.
    /// Returns whether the AI may keep running (false when the chosen child is already active).
    bool selectChaseChild();
    void updateSoundPosOnGroundAsync();
    void changeToFarChase();

    // static_param at offset 0x38
    const float* mNearDist_s{};
    // static_param at offset 0x40
    const float* mTurnDir_s{};
    // static_param at offset 0x48
    const int* mTargetUpdateIntervalMin_s{};
    // static_param at offset 0x50
    const int* mTargetUpdateIntervalMax_s{};
    // static_param at offset 0x58
    const bool* mUseViewPointSimpleOffset_s{};
    // dynamic_param at offset 0x60
    sead::Vector3f* mTargetPos_d{};
    // 0x68
    ksys::Timer mTimer;
    // 0x74
    /// Assigned 30 by enter_ but not read by any decompiled method yet.
    f32 mFarDist{};
    // 0x78
    ksys::phys::RayCastForRequest* mRayCastRequest{};
    // 0x80
    sead::Vector3f mSoundPos;
    // 0x8c
    /// Only zero-initialised by the constructor; no decompiled method reads it yet.
    bool mIsSoundPosValid{};
};
KSYS_CHECK_SIZE_NX150(ChaseSound, 0x90);

}  // namespace uking::ai
