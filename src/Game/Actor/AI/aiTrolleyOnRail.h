#pragma once

#include <xlink2/xlink2HandleSLink.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class TrolleyOnRail : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(TrolleyOnRail, ksys::act::ai::Ai)
public:
    explicit TrolleyOnRail(const InitArg& arg);
    ~TrolleyOnRail() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // dynamic_param at offset 0x38
    float* mRailDist_d{};
    // dynamic_param at offset 0x40
    float* mVelocityReduce_d{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mRailPos_d{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mRailDir_d{};

private:
    /// Handle of the sound that plays while the trolley rolls on the rail.
    xlink2::HandleSLink mRollSound;  // 0x58
    /// Linear speed of the previous frame; a sudden drop makes the trolley "break".
    f32 mLastSpeed{};  // 0x68
    /// Frames left before the break sound may be played again.
    s32 mBreakSoundCooldown{};  // 0x6c
};
KSYS_CHECK_SIZE_NX150(TrolleyOnRail, 0x70);

}  // namespace uking::ai
