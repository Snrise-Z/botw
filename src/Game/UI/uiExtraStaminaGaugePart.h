#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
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
    friend class ScreenMainScreen3D;

    u64 _b8 = 0;  // 0xb8
    /// Steps the extra energy recovery animation.
    sead::DelegateR<StaminaGaugePart, bool> mExtraEnergyDelegate{
        this, &StaminaGaugePart::stateExtraEnergyUp};  // 0xc0
    /// The position of the gauge's root pane, which the screen interpolates every frame.
    sead::Vector2f mPanePos = sead::Vector2f::zero;  // 0xe0
    /// How far the pane may still travel before the gauge has faded in completely.
    f32 mFadeDistance = 0;  // 0xe8
    /// Timer of the fade that plays while the main stamina gauge closes.
    f32 mFadeTimer = 0;  // 0xec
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
    /// Whether the player was riding a horse when the gauge anchor was last computed; the anchor
    /// only moves to the saddle height once the player has been riding for two frames.
    bool mWasRidingHorse = false;  // 0x10d
    u8 _10e[2];                    // 0x10e
};
KSYS_CHECK_SIZE_NX150(ExtraStaminaGaugePart, 0x110);

}  // namespace uking::ui
