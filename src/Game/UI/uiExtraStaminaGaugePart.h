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

class MainScreenPlayerStatusUpPart;

/// The extra stamina wheel that the DLC "extra stamina" upgrades add to the main screen.
class ExtraStaminaGaugePart : public StaminaGaugePart {
    SEAD_RTTI_OVERRIDE(ExtraStaminaGaugePart, StaminaGaugePart)

public:
    ExtraStaminaGaugePart() = default;

    void init(sead::Heap* heap, eui::LayoutEx* layout) override;
    s32 getCapturePaneCount() const override;
    f32 getValue() const override;
    f32 getMaxValue() const override;
    f32 getGaugeRange() const override;
    f32 calcSizeAnimRate(f32 max_value) const override;
    bool shouldShow() const override;

private:
    friend class ScreenMainScreen3D;
    // The pause menu's info screen stores its stamina bookkeeping in this gauge's unused tail.
    friend class ScreenPauseMenuInfo;

    u64 _b8 = 0;  // 0xb8
    /// Steps the extra energy recovery animation.
    sead::DelegateR<StaminaGaugePart, bool> mExtraEnergyDelegate{
        this, &StaminaGaugePart::stateExtraEnergyUp};  // 0xc0
    /// The position of the gauge's root pane, which the screen interpolates every frame. The
    /// pause menu's info screen stores the main stamina value in @c x here and keeps @c y zero.
    sead::Vector2f mPanePos = sead::Vector2f::zero;  // 0xe0
    /// How far the pane may still travel before the gauge has faded in completely. The pause
    /// menu's info screen stores the extra stamina value here.
    f32 mFadeDistance = 0;  // 0xe8
    /// Timer of the fade that plays while the main stamina gauge closes. The pause menu keeps it
    /// at zero.
    f32 mFadeTimer = 0;  // 0xec
    union {
        /// The radius the wheel is drawn at, in screen units; only the main screen reads it.
        f32 mGaugeRadius = 0;
        /// Player-state flags written by the pause menu's info screen into the same slot.
        u8 mPlayerStateFlags;
    };  // 0xf0
    u32 _f4 = 0;  // 0xf4
    /// The status-up part the pause menu shows the bonus effect with.
    MainScreenPlayerStatusUpPart* mSyncControl = nullptr;  // 0xf8
    /// The bonus effect the pause menu currently shows.
    s32 mBonusId = 0;  // 0x100
    /// The level of the bonus effect the pause menu currently shows.
    union {
        /// The frame rate the recovery animation plays at; only the extra stamina gauge reads it.
        f32 mRecoverAnimRate = 1.0f;
        s32 mBonusLevel;
    };  // 0x104
    /// The duration of the bonus effect the pause menu currently shows.
    f32 mBonusDuration = 0;  // 0x108
    bool _10c = false;       // 0x10c
    /// Whether the player was riding a horse when the gauge anchor was last computed; the anchor
    /// only moves to the saddle height once the player has been riding for two frames.
    bool mWasRidingHorse = false;  // 0x10d
    u8 _10e[2];                    // 0x10e
};
KSYS_CHECK_SIZE_NX150(ExtraStaminaGaugePart, 0x110);

}  // namespace uking::ui
