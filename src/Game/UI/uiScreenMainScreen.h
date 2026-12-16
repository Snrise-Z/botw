#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <prim/seadSafeString.h>
#include "Game/UI/uiDurationTimer.h"
#include "Game/UI/uiHeartGaugePart.h"
#include "Game/UI/uiMainScreenAppGaugePart.h"
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Utils/Types.h"
#include "nn/ui2d/ui2d_DynamicCast.h"

namespace sead {
class Heap;
}

namespace nn::ui2d {
class Material;
class Pane;
}  // namespace nn::ui2d

namespace eui {
class Animator;
class LayoutEx;
class TraceGaugeControl;
}  // namespace eui

namespace uking::ui {

class ItemIconPart;
class MainScreenArrowPart;
class MainScreenMsgPart;
class MainScreenPlayerStatusUpPart;
class MainScreenScopePart;
class MainScreenSinJuPart;
class MainScreenTempMeterPart;
class MainScreenWeatherPart;
class PaSensorPart;
class PartBase;

/// An actor name and the Divine Beast it belongs to; used to order the hero soul icons.
struct HeroSoulInfo {
    s32 mType;               // 0x00
    sead::SafeString mName;  // 0x08
};
KSYS_CHECK_SIZE_NX150(HeroSoulInfo, 0x18);

/// The main HUD screen: hearts, stamina, the minimap gauges and the message overlays.
class ScreenMainScreen : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenMainScreen, ScreenEx)

public:
    ScreenMainScreen();
    ~ScreenMainScreen() override;

    void initializeImpl(sead::Heap* heap) override;

private:
    /// Initialises the quest name display. The body (0x7100a1958c) has not been decompiled yet.
    void initQuestNamePart();

    /// Returns the part the owner screen's control at @a group and @a index refers to.
    PartBase* getPartBase(s32 group, s32 index);

    /// Returns the control at @a group and @a index cast to @a T, or null.
    template <typename T>
    T* getPart(s32 group, s32 index) {
        return nn::ui2d::DynamicCast<T*>(getPartBase(group, index));
    }

    nn::ui2d::Pane* mArrowPosPane;                      // 0x3610
    eui::Animator* mPosAnimator;                        // 0x3618
    eui::Animator* mCenterHeartAnimator;                // 0x3620
    eui::Animator* mDungeonAnimator;                    // 0x3628
    eui::Animator* mProModeAnimator;                    // 0x3630
    MainScreenArrowPart* mArrowPart;                    // 0x3638
    MainScreenScopePart* mScopePart;                    // 0x3640
    MainScreenMsgPart* mMsgPart;                        // 0x3648
    PartBase* mThrowingPointerPart;                     // 0x3650
    ItemIconPart* mItemIconPart;                        // 0x3658
    MainScreenPlayerStatusUpPart* mPlayerStatusUpPart;  // 0x3660
    /// Set when the player status up part must be synchronised with its animator.
    bool mPlayerStatusUpSyncPending;            // 0x3668
    u8 _669[3];                                 // 0x3669
    s32 _66c;                                   // 0x366c
    bool _670;                                  // 0x3670
    u8 _671[7];                                 // 0x3671
    HeartGaugePart mHeartGauge;                 // 0x3678
    nn::ui2d::Pane* mHeartGaugePane;            // 0x36b0
    u8 _36b8[0x20];                             // 0x36b8
    MainScreenTempMeterPart* mTempMeterPart;    // 0x36d8
    PartBase* mTimePart;                        // 0x36e0
    u8 _36e8[8];                                // 0x36e8
    eui::TraceGaugeControl* mBossGaugeControl;  // 0x36f0
    eui::LayoutEx* mBossGaugeLayout;            // 0x36f8
    u8 _3700[8];                                // 0x3700
    eui::Animator* mBossGaugeKoAnimator;        // 0x3708
    eui::Animator* mBossGaugeDamageAnimator;    // 0x3710
    eui::Animator* mBossGaugeHardModeAnimator;  // 0x3718
    u8 _3720[0x210];                            // 0x3720
    eui::LayoutEx* mSoundGaugeLayout;           // 0x3930
    eui::Animator* mSoundGaugeAnimator;         // 0x3938
    u8 _3940[0x18];                             // 0x3940
    nn::ui2d::Material* mNoiseGaugeMaterial0;   // 0x3958
    nn::ui2d::Material* mNoiseGaugeMaterial1;   // 0x3960
    eui::LayoutEx* mLocationNameLayout;         // 0x3968
    eui::LayoutEx* mLocationNameSLayout;        // 0x3970
    u8 _3978[0x118];                            // 0x3978
    DurationTimer mLocationNameTimer;           // 0x3a90
    u8 _3aa8[0x240];                            // 0x3aa8
    MainScreenAppGaugePart mAppGauge;           // 0x3ce8
    PaSensorPart* mSensorPart;                  // 0x3d68
    MainScreenWeatherPart* mWeatherPart;        // 0x3d70
    sead::PtrArray<HeroSoulInfo> mHeroSouls;    // 0x3d78
    HeroSoulInfo* mHeroSoulsBuffer[4];          // 0x3d88
    MainScreenSinJuPart* mSinJuParts[4];        // 0x3da8
    u8 _3dc8[8];                                // 0x3dc8
    eui::Animator* mSinJuAnimators[4];          // 0x3dd0
};
KSYS_CHECK_SIZE_NX150(ScreenMainScreen, 0x3df0);

}  // namespace uking::ui
