#pragma once

#include <basis/seadTypes.h>
#include <container/seadObjList.h>
#include <container/seadPtrArray.h>
#include <gfx/seadProjection.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>

#include "Game/UI/uiEnemyHpGauge.h"
#include "Game/UI/uiEnemyHpGaugeData.h"
#include "Game/UI/uiExtraStaminaGaugePart.h"
#include "Game/UI/uiMainScreen3DMarker.h"
#include "Game/UI/uiMainStaminaGaugePart.h"
#include "Game/UI/uiMarkerWidget.h"
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
class LookAtCamera;
}  // namespace sead

namespace ksys::act {
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace eui {
class Animator;
class CapturePane;
class LayoutEx;
}  // namespace eui

namespace nn::ui2d {
class Pane;
class ResourceAccessor;
}  // namespace nn::ui2d

namespace uking::ui {

class PartBase;

/// The 3D main screen: the version of the HUD that places the enemy HP gauges and the markers in
/// the world instead of on the screen.
class ScreenMainScreen3D : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenMainScreen3D, ScreenEx)

public:
    ScreenMainScreen3D();
    ~ScreenMainScreen3D() override;

    const char* getLayoutName_() const override;
    /// Builds the screen's 3D layout. Postponed until nn::ui2d::BuildResultInformation is
    /// available.
    void doBuildLayout_(const sead::SafeStringBase<char>& name,
                        nn::ui2d::ResourceAccessor* accessor) override;
    void onStageChange() override;
    void onStageLoad() override;
    void onUpdate() override;
    /// Hides the stamina wheels while a screen is in the app camera mode.
    void updateForCameraMode() override;
    /// The main screen does not handle direct messages.
    bool handleDirectMessage() override;
    /// Broker messages are accepted without being handled.
    bool handleBrokerMessage() override;

    /// Adds one enemy to the list of enemy HP gauges if it is visible to the camera.
    void addEnemyHpGaugeEntry(const EnemyHpGaugeData& entry);

    /// Queues a marker to be shown by the 3D main screen.
    bool addMarker(const MainScreen3DMarker& marker);
    /// @return whether a marker with the given id is currently shown.
    bool hasMarker(s32 id);

    /// Updates the size ramp and the display flags of the extra stamina gauge. The body
    /// (0x7100a130e8) has not been decompiled yet; only its signature is known.
    void updateExtraStaminaGauge();
    /// Updates the pose of the main stamina wheel.
    void updateMainStaminaGaugePos();
    /// Updates the pose and the alpha of the extra stamina wheel.
    void updateExtraStaminaGaugePos();
    /// Places the marker widgets over the markers that were requested this frame and updates
    /// their panes and animations.
    void updateMarkerWidgets();
    /// Updates the enemy HP gauges for this frame. The flag is unused by the original.
    void updateEnemyHpGauges(bool);
    /// Updates the attention cursor and the name of the actor it points at.
    void updateAttentionCursorAndNpcName();
    /// Updates the icon that compares the weapon the player is about to get with the weapon they
    /// have equipped, so that the icon shows whether the new weapon is worse, better or equal.
    void updateWeaponCompareIcon(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// @return the world position the stamina wheels are anchored at: the player's position, or a
    /// point below the camera once the extra stamina wheel has been built.
    sead::Vector3f getStaminaGaugeAnchorWorldPos();

private:
    /// Guards mEnemyHpGauges and the gauge id tables.
    sead::CriticalSection mEnemyHpGaugeLock;  // 0x3610

    /// The gauges that are currently shown, sorted by distance from the camera.
    sead::PtrArray<EnemyHpGauge> mEnemyHpGauges;  // 0x3650
    /// The layouts of the enemy gauge parts; one for each enemy gauge.
    sead::PtrArray<eui::LayoutEx> mEnemyGaugeLayouts;  // 0x3660
    /// The gauge parts whose layouts were closed because the gauges are hidden.
    u32 mClosedGaugePartMask = 0;  // 0x3670
    u32 _3674 = 0;                 // 0x3674
    /// The "Gauge" animators of the enemy gauge parts, one per gauge.
    sead::PtrArray<eui::Animator> mEnemyGaugeAnimators;  // 0x3678
    /// The "Number" animators of the enemy gauge parts, one per gauge.
    sead::PtrArray<eui::Animator> mEnemyGaugeNumberAnimators;  // 0x3688
    /// The "HardModeColor" animators of the enemy gauge parts, one per gauge.
    sead::PtrArray<eui::Animator> mEnemyGaugeHardModeAnimators;  // 0x3698
    EnemyHpGaugeData mEnemyHpGaugeData[10];                      // 0x36a8
    /// The possibly visible enemy gauge ids; the first free entry is -1.
    s32 mEnemyHpGaugeIds[50];  // 0x37c0
    /// The ids of the enemy gauges that were shown this frame.
    s32 mEnemyHpGaugeActiveIds[50];                             // 0x3888
    s32* mEnemyHpGaugeIdsPtr = mEnemyHpGaugeIds;                // 0x3950
    s32* mEnemyHpGaugeActiveIdsPtr = mEnemyHpGaugeActiveIds;    // 0x3958
    sead::Vector3f mEnemyHpGaugeAnchor = sead::Vector3f::zero;  // 0x3960
    bool mEnemyHpGaugeAnchorValid = false;                      // 0x396c
    u8 _396d[3];                                                // 0x396d

    sead::CriticalSection mMarkerLock;  // 0x3970

    /// The markers that were requested but are not shown yet.
    sead::FixedObjList<MainScreen3DMarker, 10> mPendingMarkers;  // 0x39b0
    /// The marker widgets; only issued markers get one of these.
    sead::FixedObjList<MarkerWidget, 10> mMarkerWidgets;  // 0x3b70

    /// The part that shows the gauge of the enemy the player is locked onto and the range it can
    /// be translated over.
    PartBase* mEnemyHpGaugePart = nullptr;      // 0x3ec0
    eui::Animator* mLockOnAnimator = nullptr;   // 0x3ec8
    eui::Animator* mLockOffAnimator = nullptr;  // 0x3ed0
    /// The lock animation that is currently playing, if any.
    eui::Animator* mActiveLockAnimator = nullptr;  // 0x3ed8
    /// The "Range" animator of the lock-on cursor; its frame follows the cursor's scale.
    eui::Animator* mRangeAnimator = nullptr;  // 0x3ee0
    /// The "Pos" animator of the lock-on cursor.
    eui::Animator* mPosAnimator = nullptr;  // 0x3ee8
    /// The "Name" animator of the enemy gauge part; it shows and hides the name of the actor the
    /// cursor points at.
    eui::Animator* mNpcNameAnimator = nullptr;  // 0x3ef0
    /// The id of the actor whose name the gauge currently shows, or -1.
    s32 mNameActorId = -1;  // 0x3ef8
    u32 _3efc = 0;          // 0x3efc
    /// The enemy gauge part's "N_Capture_00" pane.
    eui::CapturePane* mGaugeCapturePane = nullptr;  // 0x3f00
    /// The world position the lock-on cursor was last placed at.
    sead::Vector3f mAttentionTargetPos = sead::Vector3f::zero;  // 0x3f08
    u32 _3f14 = 0;                                              // 0x3f14
    /// The part that shows the name of the actor the screen is interested in.
    PartBase* mNpcNamePart = nullptr;  // 0x3f18
    /// The "Color" animator of the NPC name part.
    eui::Animator* mNpcNameColorAnimator = nullptr;  // 0x3f20
    /// The "Small" animator of the NPC name part.
    eui::Animator* mNpcNameSmallAnimator = nullptr;  // 0x3f28
    /// The id of the actor whose gauge is currently shown, or -1.
    s32 mTargetActorId = -1;         // 0x3f30
    s32 mExtraStaminaGaugeId2 = -1;  // 0x3f34
    /// Whether the icon that compares the item the player is looking at with the equipped item
    /// still has to be updated this frame; cleared by updateWeaponCompareIcon.
    bool mUpdateWeaponCompareIcon = false;  // 0x3f38
    u8 _3f39 = 0;                           // 0x3f39
    u16 _3f3a = 0;                          // 0x3f3a
    f32 mGaugeTranslateMinX = 0;            // 0x3f3c
    f32 mGaugeTranslateMaxX = 0;            // 0x3f40
    f32 mGaugeTranslateMaxY = 0;            // 0x3f44
    f32 mGaugeTranslateMinY = 0;            // 0x3f48
    u32 _3f4c = 0;                          // 0x3f4c
    u32 _3f50 = 0;                          // 0x3f50
    u32 _3f54 = 0;                          // 0x3f54
    u32 _3f58 = 0;                          // 0x3f58
    u32 _3f5c = 0;                          // 0x3f5c

    MainStaminaGaugePart mMainStaminaGauge;    // 0x3f60
    ExtraStaminaGaugePart mExtraStaminaGauge;  // 0x4090
    /// The camera the screen was last rendered with.
    sead::LookAtCamera* mProjectionCamera = nullptr;  // 0x41a0
    sead::PerspectiveProjection mProjection;          // 0x41a8
    f32 mGaugeScreenScaleX = 0;                       // 0x4268
    f32 mGaugeScreenScaleY = 0;                       // 0x426c
    sead::FixedSafeString<128> mName;                 // 0x4270
};
KSYS_CHECK_SIZE_NX150(ScreenMainScreen3D, 0x4308);

}  // namespace uking::ui
