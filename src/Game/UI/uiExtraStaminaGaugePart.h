#pragma once

#include <basis/seadTypes.h>
#include <prim/seadDelegate.h>

#include "Game/UI/uiStaminaGaugePart.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// The extra stamina wheel that the DLC "extra stamina" upgrades add to the main screen.
class ExtraStaminaGaugePart : public StaminaGaugePart {
    SEAD_RTTI_OVERRIDE(ExtraStaminaGaugePart, StaminaGaugePart)

public:
    ExtraStaminaGaugePart() = default;

    void init(sead::Heap* heap, eui::LayoutEx* layout) override;
    f32 getValue() const override;
    f32 getMaxValue() const override;
    f32 getGaugeRange() const override;
    f32 calcSizeAnimRate(f32 max_value) const override;
    bool shouldShow() const override;

private:
    u64 _b8 = 0;  // 0xb8
    /// Steps the extra energy recovery animation.
    sead::DelegateR<StaminaGaugePart, bool> mExtraEnergyDelegate{
        this, &StaminaGaugePart::stateExtraEnergyUp};  // 0xc0
    u64 _e0 = 0;                                       // 0xe0
    u64 _e8 = 0;                                       // 0xe8
    /// The radius the wheel is drawn at, in screen units.
    f32 mGaugeRadius = 0;  // 0xf0
    u32 _f4 = 0;           // 0xf4
    u64 _f8 = 0;           // 0xf8
    u32 _100 = 0;          // 0x100
    /// The frame rate the recovery animation plays at.
    f32 mRecoverAnimRate = 1.0f;  // 0x104
    bool _108 = false;            // 0x108
    u8 _109[3];                   // 0x109
    bool _10c = false;            // 0x10c
    bool _10d = false;            // 0x10d
    u8 _10e[2];                   // 0x10e
};
KSYS_CHECK_SIZE_NX150(ExtraStaminaGaugePart, 0x110);

}  // namespace uking::ui
