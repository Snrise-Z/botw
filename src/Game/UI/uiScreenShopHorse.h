#pragma once

#include <gfx/seadColor.h>
#include <prim/seadSafeString.h>
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace nn::ui2d {
class Material;
}  // namespace nn::ui2d

namespace eui {
class AnimButton;
class Animator;
class LayoutEx;
class TraceGaugeControl;
}  // namespace eui

namespace uking::ui {

/// The horse shop screen: shows the stats, appearance and registered names of the player's
/// horses and lets the player pick one.
class ScreenShopHorse : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenShopHorse, ScreenEx)

public:
    ScreenShopHorse();
    ~ScreenShopHorse() override;

    void initializeImpl(sead::Heap* heap) override;
    void onUpdate() override;
    void requestOpen() override;
    void onOpenStart() override;
    void onOpenEnd() override;
    void onCloseStart() override;
    void onCloseEnd() override;
    void onButtonOnStart(eui::AnimButton* button) override;
    void onButtonDownStart(eui::AnimButton* button) override;
    bool isEnableControl() const override;

    const char* getLayoutName_() const override;

    /// Configures the screen for one of the horse shop's modes.
    void setMode(s32 mode);

    enum Mode : s32 {
        /// Shows the info of the horse the player is riding.
        Mode_InfoOnHorse = 0,
        /// Shows the info of a horse the player has named.
        Mode_InfoOnNamedHorse = 1,
        /// The reception screen for the player's horses.
        Mode_Reception = 2,
        /// The horse selection shown when a horse is released.
        Mode_ReceptionRelease = 3,
        /// The horse selection shown when a dead horse is resurrected.
        Mode_ReceptionResurrect = 4,
        Mode_None = 5,
    };

    /// Fills the four parameter gauges (friendliness, temperament, spurs and familiarity) for the
    /// horse with the given actor name.
    void setHorseParamGauges(const sead::SafeString& name, f32 familiarity);

    /// Shows the buttons for the horses the player owns.
    void updateOwnedHorseNameButtons();
    /// Shows the buttons for the horses the player has lost.
    void updateDeadHorseNameButtons();

    /// Updates the appearance panes (colors and animations) of the horse to show.
    void updateShopHorseAppearancePanes(s32* animal_type, s32* nature, s32 collar_type);
    void setBodyConstColor0(const sead::Color4f& color);
    void setBodyConstColor1(const sead::Color4f& color);
    void setBodyConstColor2(const sead::Color4f& color);

private:
    /// The five shop entries, each with the button that selects it.
    static constexpr s32 NumShopEntries = 5;
    /// The four parameter gauges.
    static constexpr s32 NumParamGauges = 4;

    eui::Animator* mStateAnimator;                            // 0x3610
    eui::LayoutEx* mShopBtnLayouts[NumShopEntries];           // 0x3618
    eui::AnimButton* mShopButtons[NumShopEntries];            // 0x3640
    eui::Animator* mShopHorseStateAnimators[NumShopEntries];  // 0x3668
    eui::Animator* mShopStateAnimators[NumShopEntries];       // 0x3690
    s32 mMode;                                                // 0x36b8
    f32 mTimer;                                               // 0x36bc
    s32 mSelectedHorseIndex;                                  // 0x36c0
    eui::LayoutEx* mInfoLayout;                               // 0x36c8
    eui::Animator* mCharacterAnimator;                        // 0x36d0
    eui::TraceGaugeControl* mParamGauges[NumParamGauges];     // 0x36d8
    eui::LayoutEx* mHorseCaptureLayout;                       // 0x36f8
    eui::Animator* mSpAnimator;                               // 0x3700
    eui::Animator* mBodyAnimator;                             // 0x3708
    eui::Animator* mHairAnimator;                             // 0x3710
    eui::Animator* mEyeAnimator;                              // 0x3718
    nn::ui2d::Material* mBodyMaterial;                        // 0x3720
    nn::ui2d::Material* mNoseMaterial;                        // 0x3728
    nn::ui2d::Material* mHairMaterial;                        // 0x3730
    sead::Color4u8 mConstColor1;                              // 0x3738
    sead::Color4u8 mConstColor0;                              // 0x373c
    sead::Color4u8 mConstColor2;                              // 0x3740
    sead::Color4u8 mManeColor;                                // 0x3744
    /// Whether closing the screen should play the close sound.
    bool mPlayCloseSound;  // 0x3748
};
KSYS_CHECK_SIZE_NX150(ScreenShopHorse, 0x3750);

}  // namespace uking::ui
