#pragma once

#include <basis/seadTypes.h>
#include <container/seadObjList.h>
#include <container/seadPtrArray.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>

#include "Game/UI/uiDurationTimer.h"
#include "Game/UI/uiHeartGaugePart.h"
#include "Game/UI/uiHeroSoulInfo.h"
#include "Game/UI/uiLocationInfo.h"
#include "Game/UI/uiMainScreenAppGaugePart.h"
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/System/UI/ui2dTextureInfo.h"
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

/// The main HUD screen: hearts, stamina, the minimap gauges and the message overlays.
class ScreenMainScreen : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenMainScreen, ScreenEx)

public:
    ScreenMainScreen();
    ~ScreenMainScreen() override;

    const char* getLayoutName_() const override;

    void initializeImpl(sead::Heap* heap) override;
    void onInitBeforeStageGen() override;
    void onStageChange() override;
    void onUnload() override;
    void onStageLoaded() override;
    void onOpenStart() override;
    void onStageUnload() override;

    /// Sets the number of arrows shown by the arrow part, if the part exists.
    void setArrowCount(s32 count);

private:
    /// The boss gauge's info: the values forwarded to the enemy HP gauge of the 3D screen, the
    /// two name strings, the gauge id and the animation flags.
    struct BossGaugeInfo {
        BossGaugeInfo()
            : mEnemyHpGaugeParam0(0), mEnemyHpGaugeParam1(0), mEnemyHpGaugeParam2(0),
              mCurrentLife(0), mMaxLife(0), mGaugeId(-1), mPlayKoAnim(false), mShowTracing(false) {}

        u32 mEnemyHpGaugeParam0;  // 0x00
        u32 mEnemyHpGaugeParam1;  // 0x04
        f32 mEnemyHpGaugeParam2;  // 0x08
        /// The current and maximum life values the gauge fills with.
        u32 mCurrentLife;                 // 0x0c
        u32 mMaxLife;                     // 0x10
        sead::FixedSafeString<64> mName;  // 0x18
        /// The id of the gauge that is shown, or -1 if none is shown.
        s32 mGaugeId;                         // 0x70
        sead::FixedSafeString<256> mSubName;  // 0x78
        /// Whether the "KO" animation plays.
        bool mPlayKoAnim;  // 0x190
        /// Whether the gauge control also shows the tracing value.
        bool mShowTracing;  // 0x191
    };

    /// Tracks the gauge id and the frame it was last used with, for up to six gauges.
    struct BossGaugeEntry {
        s32 mId = -1;             // 0x00
        s32 mFrame = 0x7fffffff;  // 0x04
    };

    /// Initialises the quest name display. The body (0x7100a1958c) has not been decompiled yet.
    void initQuestNamePart();

    /// Resets the boss gauge and the info it displays to their idle state.
    void resetBossGaugeInfo();

    /// Returns the part the owner screen's control at @a group and @a index refers to.
    PartBase* getPartBase(s32 group, s32 index);

    /// Returns the control at @a group and @a index cast to @a T, or null.
    template <typename T>
    T* getPart(s32 group, s32 index) {
        return nn::ui2d::DynamicCast<T*>(getPartBase(group, index));
    }

    nn::ui2d::Pane* mArrowPosPane = nullptr;                      // 0x3610
    eui::Animator* mPosAnimator = nullptr;                        // 0x3618
    eui::Animator* mCenterHeartAnimator = nullptr;                // 0x3620
    eui::Animator* mDungeonAnimator = nullptr;                    // 0x3628
    eui::Animator* mProModeAnimator = nullptr;                    // 0x3630
    MainScreenArrowPart* mArrowPart = nullptr;                    // 0x3638
    MainScreenScopePart* mScopePart = nullptr;                    // 0x3640
    MainScreenMsgPart* mMsgPart = nullptr;                        // 0x3648
    PartBase* mThrowingPointerPart = nullptr;                     // 0x3650
    ItemIconPart* mItemIconPart = nullptr;                        // 0x3658
    MainScreenPlayerStatusUpPart* mPlayerStatusUpPart = nullptr;  // 0x3660
    /// Set when the player status up part must be synchronised with its animator.
    bool mPlayerStatusUpSyncPending = false;  // 0x3668
    u8 _669[3];                               // 0x3669
    /// The frame the dungeon animator was last stopped at.
    s32 mDungeonAnimFrame = 0;  // 0x366c
    /// Set while the pause menu is open.
    bool mMenuOpened = false;                   // 0x3670
    u8 _671[7];                                 // 0x3671
    HeartGaugePart mHeartGauge;                 // 0x3678
    nn::ui2d::Pane* mHeartGaugePane = nullptr;  // 0x36b0
    /// State of the heart gauge's "life up" demo, 0 when it is not running.
    s32 mHeartGaugeDemoState = 0;  // 0x36b8
    /// The frame the center heart animator is stopped at, plus one.
    u32 mCenterHeartFrame = 0;  // 0x36bc
    s32 mHeartGaugePivotX;      // 0x36c0
    s32 mHeartGaugePivotY;      // 0x36c4
    f32 mHeartGaugeDemoValue;   // 0x36c8
    s32 mHeartGaugeSavedY;      // 0x36cc
    /// The value the environment gauge showed during the previous update.
    f32 mEnvironmentGaugeValue = 0;  // 0x36d0
    /// Number of consecutive updates the environment gauge value changed.
    u16 mEnvironmentGaugeChanges = 0;                   // 0x36d4
    u8 _36d6[2];                                        // 0x36d6
    MainScreenTempMeterPart* mTempMeterPart = nullptr;  // 0x36d8
    PartBase* mTimePart = nullptr;                      // 0x36e0
    /// The time shown by the time display during the previous update, -1 if not shown yet.
    s32 mTimeDisplayHour = -1;                            // 0x36e8
    s32 mTimeDisplayMinute = -1;                          // 0x36ec
    eui::TraceGaugeControl* mBossGaugeControl = nullptr;  // 0x36f0
    eui::LayoutEx* mBossGaugeLayout = nullptr;            // 0x36f8
    /// Set while the boss gauge is shown.
    bool mBossGaugeVisible = false;  // 0x3700
    u8 _3701[3];                     // 0x3701
    /// The id of the gauge that the boss gauge currently shows, or -1 if none.
    s32 mBossGaugeShownId = -1;                           // 0x3704
    eui::Animator* mBossGaugeKoAnimator = nullptr;        // 0x3708
    eui::Animator* mBossGaugeDamageAnimator = nullptr;    // 0x3710
    eui::Animator* mBossGaugeHardModeAnimator = nullptr;  // 0x3718
    /// Counts down the boss gauge's visibility; -99 when the gauge is not shown.
    f32 mBossGaugeTimer = -99.0f;                        // 0x3720
    u8 _3724[4];                                         // 0x3724
    sead::CriticalSection mBossGaugeLock;                // 0x3728
    BossGaugeInfo mBossGaugeInfo;                        // 0x3768
    BossGaugeEntry mBossGaugeEntries[6];                 // 0x3900
    eui::LayoutEx* mSoundGaugeLayout = nullptr;          // 0x3930
    eui::Animator* mSoundGaugeAnimator = nullptr;        // 0x3938
    nn::ui2d::TextureInfo mNoiseGaugeTextureInfo;        // 0x3940
    nn::ui2d::Material* mNoiseGaugeMaterial0 = nullptr;  // 0x3958
    nn::ui2d::Material* mNoiseGaugeMaterial1 = nullptr;  // 0x3960
    eui::LayoutEx* mLocationNameLayout = nullptr;        // 0x3968
    eui::LayoutEx* mLocationNameSLayout = nullptr;       // 0x3970
    sead::FixedSafeString<256> mLocationNameText;        // 0x3978
    DurationTimer mLocationNameTimer{1.0f};              // 0x3a90
    /// Set when the queued location names must be filtered to the current region.
    bool mFilterQueuedLocationNames = false;  // 0x3aa8
    /// Set while the location and quest name displays are paused by the pause menu.
    bool mNameDisplaysPaused = false;  // 0x3aa9
    u8 _3aaa[6];                       // 0x3aaa
    /// The location name records that wait to be shown, oldest first.
    sead::FixedObjList<LocationInfo*, 5> mLocationNameQueue;  // 0x3ab0
    /// The location name records that are held back this frame.
    sead::FixedObjList<LocationInfo*, 5> mHeldLocationNames;  // 0x3b58
    /// The location name records that are currently shown.
    sead::FixedObjList<LocationInfo*, 5> mShownLocationNames;  // 0x3c00
    eui::LayoutEx* mQuestNameLayout = nullptr;                 // 0x3ca8
    eui::Animator* mQuestNameStateAnimator = nullptr;          // 0x3cb0
    eui::Animator* mQuestNameCategoryAnimator = nullptr;       // 0x3cb8
    eui::Animator* mQuestNameCheckAnimator = nullptr;          // 0x3cc0
    bool mQuestNameOpened = false;                             // 0x3cc8
    u8 _3cc9[3];                                               // 0x3cc9
    DurationTimer mQuestNameTimer{1.0f};                       // 0x3ccc
    u8 _3ce4[4];                                               // 0x3ce4
    MainScreenAppGaugePart mAppGauge;                          // 0x3ce8
    PaSensorPart* mSensorPart = nullptr;                       // 0x3d68
    MainScreenWeatherPart* mWeatherPart = nullptr;             // 0x3d70
    sead::PtrArray<HeroSoulInfo> mHeroSouls;                   // 0x3d78
    HeroSoulInfo* mHeroSoulsBuffer[4];                         // 0x3d88
    MainScreenSinJuPart* mSinJuParts[4];                       // 0x3da8
    /// Whether the Divine Beast icons were shown during the previous update.
    bool mHeroSoulIconsVisible = false;   // 0x3dc8
    bool mHeroSoulIconsVisible2 = false;  // 0x3dc9
    /// Set when the Divine Beast icons must be re-evaluated.
    bool mHeroSoulIconsDirty = false;   // 0x3dca
    u8 _3dcb[5];                        // 0x3dcb
    eui::Animator* mSinJuAnimators[4];  // 0x3dd0
};
KSYS_CHECK_SIZE_NX150(ScreenMainScreen, 0x3df0);

}  // namespace uking::ui
