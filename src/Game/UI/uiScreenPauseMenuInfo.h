#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>

#include "Game/UI/uiControlGuidePart.h"
#include "Game/UI/uiExtraStaminaGaugePart.h"
#include "Game/UI/uiHeartGaugePart.h"
#include "Game/UI/uiMainStaminaGaugePart.h"
#include "Game/UI/uiMotorcycleGaugeParts.h"
#include "Game/UI/uiNumberPart.h"
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::ui {
class Control;
}  // namespace ksys::ui

namespace eui {
class Animator;
class AnimatorSet;
class DrawInfoEx;
}  // namespace eui

namespace uking::ui {

class HeartGaugeState;
class MainScreenTempMeterPart;
class MessageGetGearPart;
class PaPauseSpIconNewPart;
class PartBase;
class ScreenMainScreen;

/// The pause menu's info screen.
class ScreenPauseMenuInfo : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenPauseMenuInfo, ScreenEx)

public:
    ScreenPauseMenuInfo();
    ~ScreenPauseMenuInfo() override;

    void onOpenStart() override;
    void doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) override;

    /// @return the frame of the pause menu's heart gauge pinch animation.
    f32 getHeartGaugePinchAnimFrame();

    /// Adds @a delta to the stamina value the main gauge fills up to.
    void applyStaminaGaugeDelta(f32 delta);
    /// Adds @a delta to the stamina value the extra stamina gauge fills up to.
    void applyExtraStaminaGaugeDelta(f32 delta);
    /// Computes the armour effect levels of the equipped armour into @a heat_level,
    /// @a cold_level and @a bonus_level.
    void calcArmorEffectLevels(s32* heat_level, s32* cold_level, s32* bonus_level);
    /// Rebuilds the bonus effect icons shown for the equipped armour.
    void updateBonusEffectIcons();
    /// Updates the armour set bonus text.
    void updateSetBonusText();

private:
    /// One entry of the bonus effect icon table.
    struct BonusEntry {
        s32 mBonusId = -1;    // 0x00
        s32 mLevel = 0;       // 0x04
        s32 mGaugeLevel = 0;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(BonusEntry, 0xc);

    HeartGaugeState* mHeartGaugeState = nullptr;                      // 0x3610
    HeartGaugePart mHeartGauge;                                       // 0x3618
    MessageGetGearPart* mMessageGetGearPart = nullptr;                // 0x3650
    NumberPart mNumberPart;                                           // 0x3658
    eui::Animator* mStateAnimator = nullptr;                          // 0x3688
    eui::Animator* mPosAnimator = nullptr;                            // 0x3690
    eui::Animator* mGanbariPosAnimator = nullptr;                     // 0x3698
    eui::Animator* mZLDecideAnimator = nullptr;                       // 0x36a0
    eui::Animator* mZRDecideAnimator = nullptr;                       // 0x36a8
    eui::Animator* mZLDisableAnimator = nullptr;                      // 0x36b0
    eui::Animator* mZRDisableAnimator = nullptr;                      // 0x36b8
    eui::AnimatorSet* mAnimatorSet = nullptr;                         // 0x36c0
    s32 _36c8 = 3;                                                    // 0x36c8
    u8 _36cc[4];                                                      // 0x36cc
    eui::Animator* mSlidePointAnimator = nullptr;                     // 0x36d0
    f32 _36d8 = 0;                                                    // 0x36d8
    u8 _36dc[4];                                                      // 0x36dc
    MainStaminaGaugePart mStaminaGauge;                               // 0x36e0
    ExtraStaminaGaugePart mExtraStaminaGauge;                         // 0x3810
    sead::Delegate2R<ScreenPauseMenuInfo, void*, void*, bool> _3920;  // 0x3920
    sead::FixedSafeString<64> _3940;                                  // 0x3940
    u8 _3998[8];                                                      // 0x3998
    MainScreenTempMeterPart* mTempMeterPart = nullptr;                // 0x39a0
    /// The heat/cold resistance levels and the further bonus level derived from the equipped
    /// armour by calcArmorEffectLevels.
    s32 mHeatResistLevel = 0;   // 0x39a8
    s32 mColdResistLevel = 0;   // 0x39ac
    s32 mBonusResistLevel = 0;  // 0x39b0
    /// The kind of resistance the environment gauge is set up for.
    s32 mResistType = 0;   // 0x39b4
    f32 mTemperature = 0;  // 0x39b8
    /// The highest resistance level granted by the equipped armour.
    s32 mMaxResistLevel = 0;  // 0x39bc
    /// Bits for the environment gauge: 1 = player state overridden, 2 = the armour resists
    /// cold, 4 = the player has the matching element state, 8 = a chemical element is active.
    u8 mEnvGaugeFlags = 0;                            // 0x39c0
    u8 _39c1[3];                                      // 0x39c1
    sead::PtrArray<PaPauseSpIconNewPart> mIconParts;  // 0x39c8
    s32 mNumBonusEntries = 0;                         // 0x39d8
    u8 _39dc[4];                                      // 0x39dc
    BonusEntry* mBonusEntries = nullptr;              // 0x39e0
    u8 _39e8[8];                                      // 0x39e8
    /// Set while an item is being held (the side widgets are switched for the hold).
    bool mIsHoldingItem = false;                 // 0x39f0
    u8 _39f1[7];                                 // 0x39f1
    ControlGuidePart mControlGuidePart;          // 0x39f8
    PartBase* _3b50 = nullptr;                   // 0x3b50
    PartBase* mSetPart = nullptr;                // 0x3b58
    eui::Animator* mSetAnimator = nullptr;       // 0x3b60
    bool mSetBonusTextShown = false;             // 0x3b68
    u8 _3b69[7];                                 // 0x3b69
    MotorcycleGaugeParts mMotorcycleGaugeParts;  // 0x3b70
    u8 _3c28[8];                                 // 0x3c28
};
KSYS_CHECK_SIZE_NX150(ScreenPauseMenuInfo, 0x3c30);

}  // namespace uking::ui
