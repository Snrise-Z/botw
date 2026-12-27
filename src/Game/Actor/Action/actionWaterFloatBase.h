#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"

namespace uking::action {

class WaterFloatBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(WaterFloatBase, ksys::act::ai::Action)
public:
    explicit WaterFloatBase(const InitArg& arg);
    ~WaterFloatBase() override = default;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void updateFloatVerticalVelocity();
    /// Updates #mFloatSpeedY without applying the velocity to the controller.
    void calcFloatSpeedY();

    // static_param at offset 0x20
    const float* mInWaterDepth_s{};
    // static_param at offset 0x28
    const float* mFloatDepth_s{};
    // static_param at offset 0x30
    const float* mFloatRadius_s{};
    // static_param at offset 0x38
    const float* mFloatCycleTime_s{};
    // static_param at offset 0x40
    const float* mChangeDepthSpeed_s{};
    // static_param at offset 0x48
    const bool* mIsCheckWaterFall_s{};

    // Vertical speed scaled for the character controller, written by enter_ and the calc helpers.
    // 0x50
    f32 mFloatSpeedY{};
    // 0x54
    ksys::act::CCAccessor mCCAccessor;

private:
    void adjustFloatSpeed(ksys::phys::CharacterController* cc, f32* speed) const;
};
KSYS_CHECK_SIZE_NX150(WaterFloatBase, 0x60);

}  // namespace uking::action
