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
#include "KingSystem/Utils/Types.h"

namespace sead {
class Camera;
class Heap;
}  // namespace sead

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace nn::ui2d {
class Pane;
class ResourceAccessor;
}  // namespace nn::ui2d

namespace uking::ui {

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

    /// Adds one enemy to the list of enemy HP gauges if it is visible to the camera.
    void addEnemyHpGaugeEntry(const EnemyHpGaugeData& entry);

    /// Queues a marker to be shown by the 3D main screen.
    bool addMarker(const MainScreen3DMarker& marker);
    /// @return whether a marker with the given id is currently shown.
    bool hasMarker(s32 id);

private:
    /// Guards mEnemyHpGauges and the gauge id tables.
    sead::CriticalSection mEnemyHpGaugeLock;  // 0x3610

    /// The gauges that are currently shown, sorted by distance from the camera.
    sead::PtrArray<EnemyHpGauge> mEnemyHpGauges;              // 0x3650
    sead::PtrArray<StaminaGaugePart> mMainStaminaGaugeParts;  // 0x3660
    u32 _3670 = 0;                                            // 0x3670
    u32 _3674 = 0;                                            // 0x3674
    sead::PtrArray<StaminaGaugePart> mStaminaGaugeParts1;     // 0x3678
    sead::PtrArray<StaminaGaugePart> mStaminaGaugeParts2;     // 0x3688
    sead::PtrArray<StaminaGaugePart> mStaminaGaugeParts3;     // 0x3698
    EnemyHpGaugeData mEnemyHpGaugeData[10];                   // 0x36a8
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

    /// The pose of the main stamina wheel: its layout and animators plus the range it can be
    /// translated over.
    eui::LayoutEx* mStaminaGaugePosLayout = nullptr;     // 0x3ec0
    eui::Animator* mStaminaGaugePosAnimator = nullptr;   // 0x3ec8
    eui::Animator* mStaminaGaugePosAnimator2 = nullptr;  // 0x3ed0
    eui::LayoutEx* mStaminaGaugeLayout = nullptr;        // 0x3ed8
    eui::Animator* mStaminaGaugeAnimator = nullptr;      // 0x3ee0
    eui::Animator* mStaminaGaugeAnimator2 = nullptr;     // 0x3ee8
    eui::Animator* mStaminaGaugeAnimator3 = nullptr;     // 0x3ef0
    s32 mStaminaGaugeId = -1;                            // 0x3ef8
    u32 _3efc = 0;                                       // 0x3efc
    void* _3f00 = nullptr;                               // 0x3f00
    void* _3f08 = nullptr;                               // 0x3f08
    u32 _3f10 = 0;                                       // 0x3f10
    u32 _3f14 = 0;                                       // 0x3f14
    void* _3f18 = nullptr;                               // 0x3f18
    void* _3f20 = nullptr;                               // 0x3f20
    void* _3f28 = nullptr;                               // 0x3f28
    s32 mExtraStaminaGaugeId = -1;                       // 0x3f30
    s32 mExtraStaminaGaugeId2 = -1;                      // 0x3f34
    u16 _3f38 = 0;                                       // 0x3f38
    u16 _3f3a = 0;                                       // 0x3f3a
    f32 mMainGaugeTranslateMinX = 0;                     // 0x3f3c
    f32 mMainGaugeTranslateMaxX = 0;                     // 0x3f40
    f32 mMainGaugeTranslateMaxY = 0;                     // 0x3f44
    f32 mMainGaugeTranslateMinY = 0;                     // 0x3f48
    u32 _3f4c = 0;                                       // 0x3f4c
    u32 _3f50 = 0;                                       // 0x3f50
    u32 _3f54 = 0;                                       // 0x3f54
    u32 _3f58 = 0;                                       // 0x3f58
    u32 _3f5c = 0;                                       // 0x3f5c

    MainStaminaGaugePart mMainStaminaGauge;    // 0x3f60
    ExtraStaminaGaugePart mExtraStaminaGauge;  // 0x4090
    /// The camera the screen was last rendered with.
    sead::Camera* mProjectionCamera = nullptr;  // 0x41a0
    sead::PerspectiveProjection mProjection;    // 0x41a8
    f32 mGaugeScreenScaleX = 0;                 // 0x4268
    f32 mGaugeScreenScaleY = 0;                 // 0x426c
    sead::FixedSafeString<128> mName;           // 0x4270
};
KSYS_CHECK_SIZE_NX150(ScreenMainScreen3D, 0x4308);

}  // namespace uking::ui
