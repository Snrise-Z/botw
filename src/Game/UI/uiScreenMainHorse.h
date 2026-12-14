#pragma once

#include <container/seadSafeArray.h>
#include <prim/seadSafeString.h>
#include "Game/UI/uiDurationTimer.h"
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace sead {
class Heap;
}

namespace uking::ui {

/// The horse-spur (charge attack) gauge shown while the player rides a horse.
class ScreenMainHorse : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenMainHorse, ScreenEx)

public:
    ScreenMainHorse();
    ~ScreenMainHorse() override;

    void initializeImpl(sead::Heap* heap) override;
    void onUpdate() override;
    void onOpenStart() override;
    void onCloseEnd() override;

    const char* getLayoutName_() const override;

    /// Opens the screen if the player is riding a horse that can charge.
    void openIfRidingHorse();

    /// Advances the timer that controls the flashing spur gauge.
    void updateSpurGauge();

private:
    static constexpr s32 NumSpeedUp = 10;
    static constexpr s32 NumSpeedUpEx = 3;

    sead::SafeArray<eui::LayoutEx*, NumSpeedUp> mSpeedUpLayouts{};           // 0x3610
    sead::SafeArray<eui::LayoutEx*, NumSpeedUpEx> mSpeedUpExLayouts{};       // 0x3660
    sead::SafeArray<eui::Animator*, NumSpeedUp> mSpeedUpGoAnimators{};       // 0x3678
    sead::SafeArray<eui::Animator*, NumSpeedUp> mSpeedUpReAnimators{};       // 0x36c8
    sead::SafeArray<eui::Animator*, NumSpeedUp> mSpeedUpFlashAnimators{};    // 0x3718
    sead::SafeArray<eui::Animator*, NumSpeedUp> mSpeedUpTypeAnimators{};     // 0x3768
    sead::SafeArray<eui::Animator*, NumSpeedUp> mSpeedUpLoopDLCAnimators{};  // 0x37b8
    eui::Animator* mNumAnimator;                                             // 0x3808
    sead::SafeArray<eui::Animator*, NumSpeedUpEx> mSpeedUpExGoAnimators;     // 0x3810
    sead::SafeArray<eui::Animator*, NumSpeedUpEx> mSpeedUpExTypeAnimators;   // 0x3828
    eui::Animator* mExtraInAnimator;                                         // 0x3840
    eui::Animator* mExUseAnimator;                                           // 0x3848
    DurationTimer mTimer{1.0f};                                              // 0x3850
    /// The horse's maximum number of spurs.
    s32 mSpurMax = 0;  // 0x3868
    /// The number of spurs currently shown by the gauge.
    s32 mSpurCount = 0;  // 0x386c
};
KSYS_CHECK_SIZE_NX150(ScreenMainHorse, 0x3870);

}  // namespace uking::ui
