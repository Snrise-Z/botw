#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraRumble : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(CameraRumble, ksys::act::ai::Action)
public:
    explicit CameraRumble(const InitArg& arg);

    void loadParams_() override;

protected:
    bool oneShot_() override;

    // dynamic2_param at offset 0x20
    int* mPattern_d{};
    // dynamic2_param at offset 0x28
    int* mCount_d{};
    // dynamic2_param at offset 0x30
    float* mPower_d{};
    // dynamic2_param at offset 0x38
    bool* mSideways_d{};
    /// Copy of the Count parameter, clamped to [1, 255] when the rumble is started.
    u8 mCount{1};  // 0x40
};
KSYS_CHECK_SIZE_NX150(CameraRumble, 0x48);

}  // namespace uking::action
