#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

/// Selects the "Gear1" to "Gear4" child of the gear the animal can see its target from. The gear
/// is lowered while the line of sight is blocked and raised again once the restriction timer has
/// run out and the line of sight from the next gear is clear.
class AnimalLineOfSightSelector : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AnimalLineOfSightSelector, ksys::act::ai::Ai)
public:
    explicit AnimalLineOfSightSelector(const InitArg& arg);
    ~AnimalLineOfSightSelector() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Lowers the gear by one and switches to the child for it, unless the gear is already at the
    /// minimum gear.
    void gearDown();
    /// Raises the gear by one and switches to the child for it, unless the gear is already at the
    /// maximum gear.
    void gearUp();
    /// Switches to the child for @a gear and restarts the gear-up restriction timer.
    void changeToGearChild(s32 gear);

    // static_param at offset 0x38
    const int* mStartGear_s{};
    // static_param at offset 0x40
    const int* mMinGear_s{};
    // static_param at offset 0x48
    const int* mMaxGear_s{};
    // static_param at offset 0x50
    const float* mGearUpRestrictionFrames_s{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};

    // 0x60: counts down the frames during which the gear may not be raised.
    ksys::Timer mGearUpRestrictionTimer{};
    // 0x6c: set while the gear-up restriction timer is running.
    bool mIsGearUpRestricted = true;
    // 0x70: the gear the animal is currently in.
    s32 mGear = 0;
};
KSYS_CHECK_SIZE_NX150(AnimalLineOfSightSelector, 0x78);

}  // namespace uking::ai
