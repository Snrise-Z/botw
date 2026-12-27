#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class CharacterController;
}

namespace uking::act {
class Rideable;
}

namespace uking::behavior {

class HorseSlipBehavior : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(HorseSlipBehavior, ksys::act::ai::Behavior)
public:
    explicit HorseSlipBehavior(const InitArg& arg);
    ~HorseSlipBehavior() override;

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    void applySlipAngleForGear(ksys::phys::CharacterController* cc, const act::Rideable* rideable);
    bool isOnSlipSlope(const ksys::phys::CharacterController* cc) const;

    const f32* mSlipAngleDeg_s{};
    const f32* mSlipAngleDegGear1_s{};
    const f32* mSlipAngleDegGear2_s{};
    const f32* mSlipAngleDegGear3_s{};
    const f32* mSlipAngleDegGearTop_s{};
    const f32* mSlipEndAngleDeg_s{};
    const f32* mMaxSlipAngleDeg_s{};
    const f32* mSlipFramesThreshold_s{};
    const f32* mSlipValueThreshold_s{};
    const f32* mSlipRecoveryFactor_s{};
    const f32* mSlipVelocityMax_s{};
    const f32* mSlipVelocityAddScale_s{};
    const f32* mSlipSpeedAttn_s{};
    const f32* mLimitGear1FrameThreshold_s{};
    f32 mSlipFrames{};
    f32 mLimitGear1Frames{};
};
KSYS_CHECK_SIZE_NX150(HorseSlipBehavior, 0xa0);

}  // namespace uking::behavior
