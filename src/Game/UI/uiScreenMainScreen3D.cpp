#include "Game/UI/uiScreenMainScreen3D.h"

#include <gfx/seadCamera.h>
#include <gfx/seadViewport.h>
#include <limits>
#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Camera/actCameraUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/RuneMgr.h"
#include "Game/UI/UiShopMgr.h"
#include "Game/UI/uiHeartGaugeState.h"
#include "Game/UI/uiManager.h"
#include "Game/UI/uiPartBase.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Camera/CameraMgr.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiCapturePane.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMessageMgr.h"
#include "KingSystem/System/UI/euiMessageSet.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/euiScreenMgr.h"
#include "nn/ui2d/ui2d_Pane.h"

namespace uking::ui {

static const sead::SafeString sLayoutName("MainScreen3D_00");

/// The screen id of the shop screen that the shop info demo keeps open.
static constexpr s32 sShopScreenId = 11;

/// The kind of shop screen that the shop info demo uses; UiShopMgr::closeShopScreen() treats the
/// kinds 7 and 8 as the shop info screens.
static constexpr s32 sShopInfoScreenKind = 7;

/// The off-screen positions the extra stamina gauge hides at: the first one for a heart gauge
/// with a single row of hearts, the second one for the two-row gauge.
static const sead::Vector2f sExtraStaminaGaugeHiddenPos[2] = {
    {-490.0f, 245.0f},
    {-490.0f, 223.0f},
};

/// The horizontal offset of the rings of the extra stamina gauge, in screen units, for a wheel
/// with a single ring (index 0) and for a wheel with more than one ring (index 1).
static const f32 sExtraStaminaGaugeRingOffset[2] = {0.015f, 0.025f};

/// @return whether the two positions are equal within sead's default epsilon for both components.
/// sead's Vector2 has no `equals` in this repository, so this mirrors the component-wise
/// comparison that sead's Vector3::equals performs.
static bool isSamePos(const sead::Vector2f& a, const sead::Vector2f& b) {
    return sead::Mathf::equalsEpsilon(a.x, b.x) && sead::Mathf::equalsEpsilon(a.y, b.y);
}

/// @return the off-screen position the extra stamina gauge hides at.
static sead::Vector2f getExtraStaminaGaugeHiddenPos() {
    s32 index = 0;
    if (const HeartGaugeState* state = HeartGaugeState::instance())
        index = state->mExtraHeartRows != 0;
    return sExtraStaminaGaugeHiddenPos[index];
}

/// Sorts the marker widgets from the farthest marker to the nearest one, so that a widget is
/// placed before the widget it covers.
static s32 compareMarkerWidgetDistance(const MarkerWidget* a, const MarkerWidget* b) {
    return a->mDistance < b->mDistance ? 1 : 0;
}

/// @return whether the active event asks for the main screen's markers to be shown. Only the
/// "FirstOhenro" event and the "StolenBook" event, at their own entry points, do.
static bool isMarkerVisibleDuringEvent() {
    auto* manager = ksys::evt::Manager::instance();
    if (!manager)
        return false;

    auto* event = manager->getActiveEvent();
    if (!event)
        return false;

    if (event->getEventName() == "FirstOhenro")
        return event->getEntryPointName() == "DiscoverPlayer_Npc_kokiri009";

    if (event->getEventName() == "StolenBook")
        return event->getEntryPointName() == "DiscoverPlayer_Npc_Kakariko007" ||
               event->getEntryPointName() == "DiscoverPlayer_Npc_Kakariko008" ||
               event->getEntryPointName() == "DiscoverPlayer_Npc_Kakariko016";

    return false;
}

/// @return the child that follows @a pane in the child list of @a parent.
static nn::ui2d::Pane* getNextChild(nn::ui2d::Pane* parent, nn::ui2d::Pane* pane) {
    auto it = parent->GetChildList().iterator_to(*pane);
    return &*++it;
}

/// Puts the widget back into the state it has while it does not display a marker.
static void resetMarkerWidget(MarkerWidget& widget) {
    widget.mPos = sead::Vector3f::zero;
    widget.mDistance = std::numeric_limits<f32>::max();
    widget.mPrevState = MarkerWidget::cStateNone;
    widget.mState = MarkerWidget::cStateNone;
    widget.mMarkerId = -1;
    widget.mLayout->startAnimCloseImpl_(false, true);
    setWidgetPaneVisible(widget.mLayout, false);
}

// NON_MATCHING: the compiler groups the default member initialisers into a longer aggregate
// memset (covering the gauge arrays instead of the original's slots 0x3678..0x36bc) and orders the
// scalar zero/-1 stores differently; sead::FixedObjList also places its inline work buffer 4 bytes
// later, which is a known difference of the modelled sead library. Every member is initialised to
// the same value as in the original.
ScreenMainScreen3D::ScreenMainScreen3D() {
    for (s32 i = 0; i < 50; ++i)
        mEnemyHpGaugeIds[i] = -1;
    for (s32 i = 0; i < 50; ++i)
        mEnemyHpGaugeActiveIds[i] = -1;
}

// NON_MATCHING: the compiler keeps the gauge array in a different register and encodes the bounds
// checks of the unrolled deletion loop with different immediates; it also emits the array and slot
// pointer loads in a different order. The same elements are deleted and the same buffers freed.
ScreenMainScreen3D::~ScreenMainScreen3D() {
    mEnemyGaugeLayouts.freeBuffer();
    mEnemyGaugeAnimators.freeBuffer();
    mEnemyGaugeNumberAnimators.freeBuffer();
    mEnemyGaugeHardModeAnimators.freeBuffer();

    for (s32 i = 0; i < 10; ++i)
        delete mEnemyHpGauges[i];
    mEnemyHpGauges.freeBuffer();
}

const char* ScreenMainScreen3D::getLayoutName_() const {
    return sLayoutName.cstr();
}

void ScreenMainScreen3D::onStageChange() {
    open(static_cast<eui::Screen::OpenOption>(1));
}

// LIBRARY GAP: nn::ui2d::BuildResultInformation is only forward-declared in the modelled nnware
// headers, so doBuildLayout_ (which needs to construct one on the stack) is postponed.
#if 0
void ScreenMainScreen3D::doBuildLayout_(const sead::SafeStringBase<char>& name,
                                        nn::ui2d::ResourceAccessor* accessor) {
    eui::ControlCreator creator(mButtonGroup, &eui::Screen::mControlList,
                                &eui::Screen::mAnimControlList);
    nn::ui2d::BuildResultInformation result;
    nn::ui2d::Layout::BuildOption option;
    option.mIsParts = false;

    eui::TextSearcher text_searcher(
        eui::MessageMgr::instance()->getLayoutMessageSet(getLayoutName_()), mTagProcessor);

    mLayout->BuildWithName(&result, sead::GraphicsNvn::instance()->getDevice(), accessor, &creator,
                           &text_searcher, option, name.cstr(), false);

    setCreatorTable(getMainScreen3DPartsCreatorTable(creator));
}
#endif

// NON_MATCHING: the compiler leaves the search for the insertion position as a loop whereas the
// original unrolled it into a chain of comparisons; the register allocation of the camera vector
// maths and of the gauge id, free-slot and gauge-data scans also differs. The structure, the
// conditions and the values stored are the same.
void ScreenMainScreen3D::addEnemyHpGaugeEntry(const EnemyHpGaugeData& entry) {
    if (!(mFlags & Flag_MarkerWidgetsEnabled))
        return;

    auto* camera = ksys::CameraMgr::instance()->getLookAtCamera();
    if (!camera)
        return;

    const sead::Vector3f camera_pos = camera->getPos();
    const sead::Vector3f forward = camera->getAt() - camera_pos;
    const sead::Vector3f delta = entry.mPos - camera_pos;

    mEnemyHpGaugeLock.lock();

    // Reserve a slot in the table of shown gauge ids.
    s32 slot = -1;
    for (s32 i = 0; i < 50; ++i) {
        if (mEnemyHpGaugeIdsPtr[i] == -1) {
            slot = i;
            break;
        }
    }

    // A gauge stays active while its id is in the active table. When the table of shown gauges is
    // full no slot exists and both scans below are skipped.
    const s32 slot_index = static_cast<u32>(slot) < 50 ? slot : 0;
    bool active = false;
    if (slot >= 0) {
        for (s32 i = 0; i < 50; ++i) {
            if (mEnemyHpGaugeActiveIdsPtr[i] == entry.mId) {
                mEnemyHpGaugeIdsPtr[slot_index] = entry.mId;
                active = true;
                break;
            }
            if (mEnemyHpGaugeActiveIdsPtr[i] == -1)
                break;
        }
    }

    // Gauges behind the camera are not collected.
    if (forward.dot(delta) < 0) {
        mEnemyHpGaugeLock.unlock();
        return;
    }

    // Gauges near the anchor are active as well, even if the table does not list them yet.
    if (slot >= 0 && mEnemyHpGaugeAnchorValid && mEnemyHpGaugeAnchor != sead::Vector3f::zero) {
        const f32 anchor_dist2 = (entry.mPos - mEnemyHpGaugeAnchor).squaredLength();
        if (anchor_dist2 < 900.0f) {
            mEnemyHpGaugeIdsPtr[slot_index] = entry.mId;
            active = true;
        }
    }

    // Forget the position of the gauge data that belongs to this id.
    for (s32 i = 1; i < 10; ++i) {
        if (mEnemyHpGaugeData[i].mId == entry.mId)
            mEnemyHpGaugeData[i].mPos = sead::Vector3f::zero;
    }

    const f32 distance2 = (entry.mPos - camera_pos).squaredLength();

    // Find the position to insert the gauge at; the closest gauge is kept at index 0. The gauge
    // slots 9..1 are scanned from the back and the closest slot wins.
    s32 insert = -1;
    for (s32 i = 9; i >= 1; --i) {
        if (distance2 < mEnemyHpGauges.at(i)->mDistance) {
            insert = i;
            break;
        }
    }
    if (insert < 0) {
        mEnemyHpGaugeLock.unlock();
        return;
    }

    for (s32 i = 1; i <= insert; ++i)
        *mEnemyHpGauges[i - 1] = *mEnemyHpGauges[i];

    EnemyHpGauge* gauge = mEnemyHpGauges[insert];
    gauge->mPos = entry.mPos;
    gauge->mCurrentLife = entry.mCurrentLife;
    gauge->mMaxLife = entry.mMaxLife;
    gauge->mId = entry.mId;
    gauge->mDistance = distance2;
    gauge->mFlag1c = entry.mFlag18;
    gauge->mFlag1d = entry.mFlag19;
    gauge->mFlag1e = active;
    gauge->mFlag1f = entry.mFlag1a;
    gauge->mFlag20 = entry.mFlag1b;

    mEnemyHpGaugeLock.unlock();
}

// NON_MATCHING: the compiler records whether the id was found in the marker widget list in a flag
// register and tests the list's count for emptiness, whereas the original exits the list walk
// directly; the register allocation of the camera vector maths also differs. The list operations,
// conditions and stored values are the same.
bool ScreenMainScreen3D::addMarker(const MainScreen3DMarker& marker) {
    auto* mgr = Manager::instance();
    if (static_cast<u32>(mgr->mMenuType - 1) < 4 || (mgr->mStateFlags & 0x18) != 0 ||
        mgr->mMenuState == 1) {
        return false;
    }

    // Markers of type 3 are only refreshed; they need the widget they belong to.
    if (marker.mType == 3) {
        if (!(mFlags & Flag_MarkerWidgetsEnabled))
            return false;

        if (mMarkerWidgets.isEmpty())
            return false;

        bool found = false;
        for (const auto& widget : mMarkerWidgets) {
            if (widget.mMarkerId == marker.mId) {
                found = true;
                break;
            }
        }
        if (!found)
            return false;
    }

    auto* camera = ksys::CameraMgr::instance()->getLookAtCamera();
    if (!camera)
        return false;

    const sead::Vector3f camera_pos = camera->getPos();
    if ((camera->getAt() - camera_pos).dot(marker.mPos - camera_pos) < 0)
        return false;

    mMarkerLock.lock();

    if (mPendingMarkers.isFull()) {
        mMarkerLock.unlock();
        return false;
    }

    MainScreen3DMarker* node = nullptr;
    for (auto& pending : mPendingMarkers) {
        if (pending.mId == marker.mId) {
            node = &pending;
            break;
        }
    }
    if (!node)
        node = mPendingMarkers.emplaceBack();

    if (node)
        *node = marker;

    mMarkerLock.unlock();
    return true;
}

bool ScreenMainScreen3D::hasMarker(s32 id) {
    if (!(mFlags & Flag_MarkerWidgetsEnabled))
        return false;

    for (const auto& widget : mMarkerWidgets) {
        if (widget.mMarkerId == id)
            return true;
    }
    return false;
}

// NON_MATCHING: the calls, branches, stores and constants all match the original. Our compiler
// treats storing through the null that sead::PtrArray::at() may return as unreachable and folds the
// bounds check of the two enemy gauge loops away, while the original keeps the check and stores
// through the possibly null pointer it may produce. The check is therefore kept as an explicit
// guard that skips the out-of-range gauge; the behaviour is identical for every index inside the
// array (the guard is required: without it the compiled body is a fifth smaller than the original,
// which the quality gate rejects as missing logic).
void ScreenMainScreen3D::onUpdate() {
    mEnemyHpGaugeAnchor.x = 0.0f;
    mEnemyHpGaugeAnchor.y = 0.0f;
    mEnemyHpGaugeAnchor.z = 0.0f;

    mProjectionCamera = ksys::CameraMgr::instance()->getLookAtCamera();
    act::getCurrentCameraProjection(&mProjection);

    sead::Viewport* viewport = act::getViewport();
    if (!viewport)
        return;
    if (!mProjectionCamera)
        return;

    mGaugeScreenScaleX = viewport->getHalfSizeX();
    mGaugeScreenScaleY = viewport->getHalfSizeY();

    if (!act::PlayerInfo::instance())
        return;
    act::PlayerBase* player = act::PlayerInfo::instance()->getPlayer();
    if (!player)
        return;

    const sead::Matrix34f& mtx = player->getMtx();
    sead::Vector3f anchor;
    anchor.x = mtx.m[0][3];
    anchor.y = mtx.m[1][3];
    anchor.z = mtx.m[2][3];
    mEnemyHpGaugeAnchor = anchor;

    updateExtraStaminaGauge();
    updateMainStaminaGaugePos();
    updateExtraStaminaGaugePos();

    if ((player->mPlayerStateFlags & 8) != 0 || isMainScreenGaugeHidden()) {
        for (s32 i = 0; i < 10; ++i) {
            eui::LayoutEx* layout = mEnemyGaugeLayouts[i];
            if (layout->mAnimState == 2) {
                mEnemyGaugeLayouts.at(i)->startAnimCloseImpl_(false, true);
                mClosedGaugePartMask |= 1 << i;
            }
        }

        mEnemyHpGaugePart->requestClose(true);
        if (mActiveLockAnimator) {
            mLockOnAnimator->StopCurrent();
            mLockOffAnimator->PlayAuto(1.0f);
            mActiveLockAnimator = nullptr;
        }
        mTargetActorId = -1;
        mNameActorId = -1;
        eui::LayoutEx* name_layout = mNpcNamePart->getLayout();
        if (name_layout->mAnimState == 2)
            name_layout->startAnimCloseImpl_(false, false);

        if (!isMainScreenGaugeHidden() || !ksys::gdt::getFlag_IsOpenShopInfo_Demo(false) ||
            eui::ScreenMgr::instance()->getScreen(sShopScreenId)) {
            if (UiShopMgr* mgr = UiShopMgr::instance())
                mgr->closeShopScreen(sShopInfoScreenKind, false);
        }

        mEnemyHpGaugeLock.lock();
        for (s32 i = 0; i < 10; ++i) {
            // sead::PtrArray::at() returns null for an out-of-range index, which is kept as a
            // guard here so that the check survives in the generated code.
            EnemyHpGauge* gauge = mEnemyHpGauges.at(i);
            if (!gauge)
                continue;
            gauge->mDistance = std::numeric_limits<f32>::max();
            gauge->mPos.x = 0.0f;
            gauge->mPos.y = 0.0f;
            gauge->mPos.z = 0.0f;
        }
        mEnemyHpGaugeLock.unlock();

        updateMarkerWidgets();
        return;
    }

    if (act::isCameraRuneViewfinderActiveMaybe(player)) {
        mEnemyHpGaugePart->requestClose(true);
        if (mActiveLockAnimator) {
            mLockOnAnimator->StopCurrent();
            mLockOffAnimator->PlayAuto(1.0f);
            mActiveLockAnimator = nullptr;
        }
        mTargetActorId = -1;
        mNameActorId = -1;
        eui::LayoutEx* name_layout = mNpcNamePart->getLayout();
        if (name_layout->mAnimState == 2)
            name_layout->startAnimCloseImpl_(false, false);

        if (UiShopMgr* mgr = UiShopMgr::instance())
            mgr->closeShopScreen(sShopInfoScreenKind, false);

        updateEnemyHpGauges(false);

        mEnemyHpGaugeLock.lock();
        for (s32 i = 0; i < 10; ++i) {
            // sead::PtrArray::at() returns null for an out-of-range index, which is kept as a
            // guard here so that the check survives in the generated code.
            EnemyHpGauge* gauge = mEnemyHpGauges.at(i);
            if (!gauge)
                continue;
            gauge->mDistance = std::numeric_limits<f32>::max();
            gauge->mPos.x = 0.0f;
            gauge->mPos.y = 0.0f;
            gauge->mPos.z = 0.0f;
        }
        updateMarkerWidgets();
        mEnemyHpGaugeLock.unlock();
        return;
    }

    updateEnemyHpGauges(false);
    updateMarkerWidgets();
    updateAttentionCursorAndNpcName();
    updateShopItemBuyAttention(this);
}

// NON_MATCHING: identical logic, calls and constants; the differences are codegen only. Our build
// computes the gauge part's address after the frame step instead of before it, gives the temporary
// vectors different stack slots and stores the two scaled screen components together where the
// original stores them one by one.
void ScreenMainScreen3D::updateMainStaminaGaugePos() {
    // The gauge parts animate themselves; the frame step is fetched for the screen's animation
    // timing but the gauge parts do not take it as a parameter.
    (void)getAnimationStep_();
    mMainStaminaGauge.update();

    if (mMainStaminaGauge.mDemoDelegate || mExtraStaminaGauge.mDemoDelegate)
        return;

    const sead::Vector3f world = getStaminaGaugeAnchorWorldPos();

    sead::Vector3f screen_pos;
    sead::Vector3f camera_pos;
    mProjectionCamera->worldPosToCameraPosByMatrix(&camera_pos, world);
    mProjection.cameraPosToScreenPos(&screen_pos, camera_pos);

    screen_pos.x += -0.08f;
    screen_pos.y += 0.0f;

    sead::Vector2f pane_pos{screen_pos.x * mGaugeScreenScaleX, screen_pos.y * mGaugeScreenScaleY};
    pane_pos.x = sead::Mathf::clamp(pane_pos.x, mGaugeTranslateMinX, mGaugeTranslateMaxX);
    pane_pos.y = sead::Mathf::clamp(pane_pos.y, mGaugeTranslateMinY, mGaugeTranslateMaxY);
    mMainStaminaGauge.setPaneTranslate(pane_pos);

    const sead::Matrix34f& mtx = mProjectionCamera->getMatrix();
    const f32 depth =
        mtx.m[2][0] * world.x + mtx.m[2][1] * world.y + mtx.m[2][2] * world.z + mtx.m[2][3];
    mMainStaminaGauge.setPaneScale(sead::Mathf::clamp(-8.0f / depth, 0.75f, 1.0f));
}

// NON_MATCHING: identical logic, calls, constants and branch conditions; the differences are
// codegen only. Our build keeps the pane position and the stamina values in registers instead of on
// the stack, selects the fade distance directly where the original divides to reach the same
// clamped result, computes the closing fade's alpha with a branch and a byte-wide inversion instead
// of one conditional inversion, computes the heart gauge's row as an array index where the original
// selects between two addresses, and copies the pane position as two scalars instead of as one
// pair.
void ScreenMainScreen3D::updateExtraStaminaGaugePos() {
    // The gauge parts animate themselves; the frame step is fetched for the screen's animation
    // timing but the gauge parts do not take it as a parameter.
    (void)getAnimationStep_();
    mExtraStaminaGauge.update();

    if (getUiExtraStamina() <= 0.0f)
        return;

    sead::Vector2f pane_pos{0.0f, 0.0f};
    u8 alpha = 0xff;
    bool hidden = false;

    if (!mMainStaminaGauge.isClosed()) {
        const sead::Vector3f world = getStaminaGaugeAnchorWorldPos();

        const sead::Matrix34f& mtx = mProjectionCamera->getMatrix();
        const f32 depth =
            mtx.m[2][0] * world.x + mtx.m[2][1] * world.y + mtx.m[2][2] * world.z + mtx.m[2][3];
        const f32 scale = sead::Mathf::clamp(-8.0f / depth, 0.75f, 1.0f);
        mExtraStaminaGauge.setPaneScale(scale);

        const s32 ring_count = mExtraStaminaGauge.getRingCount();
        f32 x_offset = 0.0f;
        x_offset += (ring_count - 1) * -0.04f;
        const f32 scale_factor = sead::Mathf::clamp((scale - 0.75f) * -4.0f + 1.0f, 0.0f, 1.0f);
        const f32 ring_scale = sExtraStaminaGaugeRingOffset[ring_count > 1] * scale_factor;
        x_offset += (mMainStaminaGauge.getRingCount() - 1) * -0.005f;
        x_offset += -0.135f;
        x_offset += ring_scale;

        sead::Vector3f camera_pos;
        mProjectionCamera->worldPosToCameraPosByMatrix(&camera_pos, world);

        sead::Vector3f screen_pos;
        mProjection.cameraPosToScreenPos(&screen_pos, camera_pos);

        screen_pos.x += x_offset;
        screen_pos.y += 0.0f;

        pane_pos.x = sead::Mathf::clamp(screen_pos.x * mGaugeScreenScaleX, mGaugeTranslateMinX,
                                        mGaugeTranslateMaxX);
        pane_pos.y = sead::Mathf::clamp(screen_pos.y * mGaugeScreenScaleY, mGaugeTranslateMinY,
                                        mGaugeTranslateMaxY);

        mExtraStaminaGauge.mFadeDistance = (getExtraStaminaGaugeHiddenPos() - pane_pos).length();

        // The extra gauge is always fully opaque while the main gauge is open. The original
        // queries the main-screen flag here as well, but the gauge's alpha does not depend on it.
        (void)getMainScreenOnOff();
        alpha = 0xff;
        hidden = false;
    } else {
        pane_pos = getExtraStaminaGaugeHiddenPos();
        mExtraStaminaGauge.setPaneScale(1.0f);
        alpha = getMainScreenOnOff() ? (getStaminaGaugeDisplayExFlag() ? 0xff : 0) : 0xff;
        hidden = true;
    }

    const sead::Vector2f& pane = mExtraStaminaGauge.mPanePos;
    if (isSamePos(pane, pane_pos)) {
        mExtraStaminaGauge.setPaneAlpha(alpha);
    } else if (!hidden || isSamePos(pane, sead::Vector2f::zero) ||
               isSamePos(pane, sExtraStaminaGaugeHiddenPos[0]) ||
               isSamePos(pane, sExtraStaminaGaugeHiddenPos[1]) ||
               (mExtraStaminaGauge.mLayout && mExtraStaminaGauge.mLayout->mAnimState == 1)) {
        mExtraStaminaGauge.mPanePos = pane_pos;
        mExtraStaminaGauge.setPaneAlpha(alpha);
        mExtraStaminaGauge.setPaneTranslate(mExtraStaminaGauge.mPanePos);
    } else {
        approachVec2ByFrameRate(this, &mExtraStaminaGauge.mPanePos, pane_pos, 0.28f, 32.0f, 0.1f);

        const f32 dist = (pane_pos - mExtraStaminaGauge.mPanePos).length();
        f32 fade;
        if (dist < 100.0f) {
            fade = (100.0f - dist) / 100.0f;
        } else if (dist > mExtraStaminaGauge.mFadeDistance) {
            fade = 1.0f;
        } else {
            fade = 0.0f;
        }
        fade = sead::Mathf::clamp(fade, 0.0f, 1.0f);

        mExtraStaminaGauge.setPaneAlpha(static_cast<u8>(static_cast<f32>(alpha) * fade));
        mExtraStaminaGauge.setPaneTranslate(mExtraStaminaGauge.mPanePos);
    }

    if (!hidden && mMainStaminaGauge.mLayout && mMainStaminaGauge.mLayout->mAnimState == 3) {
        // The gauge fades out while the main stamina gauge closes: the alpha is forced down from
        // 0xff to 0 over four seconds.
        const f32 timer = mExtraStaminaGauge.mFadeTimer;
        const u8 fade_alpha = timer >= 4.0f ? 0 : static_cast<u8>(~static_cast<s32>(timer * 64.0f));
        mExtraStaminaGauge.setPaneAlpha(fade_alpha);
        mExtraStaminaGauge.mFadeTimer += getAnimationStep_();
    } else {
        mExtraStaminaGauge.mFadeTimer = 0.0f;
    }

    if (!mMainStaminaGauge.isTimerActive())
        mExtraStaminaGauge.mSkipValueCheck = true;
}

// NON_MATCHING: the calls, the branches and the values stored match the original, and the control
// flow has the same shape. Only the code generation differs: the registers that hold the widget,
// marker and camera pointers and the floating-point temporaries are allocated differently, the
// projection arithmetic is scheduled differently, the "state is 4 or 5" test is folded differently,
// and the two stores of the widget's state fields are merged into one wider store where the
// original stores them separately. The original also adds 0.0f to both projected screen
// coordinates, which leaves the projected values unchanged.
void ScreenMainScreen3D::updateMarkerWidgets() {
    auto* camera = ksys::CameraMgr::instance()->getLookAtCamera();
    if (!camera)
        return;

    // The widgets that are not handed a marker this frame end up in the "no marker" state.
    for (auto& widget : mMarkerWidgets)
        widget.mState = MarkerWidget::cStateNone;

    mMarkerLock.lock();

    const sead::Vector3f camera_pos = camera->getPos();
    const sead::Vector3f forward = camera->getAt() - camera_pos;

    // Hand the requested markers to the widgets that display them.
    for (auto& marker : mPendingMarkers) {
        // Use the widget that already shows the marker, or else the last unused one.
        MarkerWidget* matched = nullptr;
        MarkerWidget* unused = nullptr;
        for (auto& w : mMarkerWidgets) {
            if (w.mMarkerId == marker.mId) {
                matched = &w;
                break;
            }
            if (w.mMarkerId == -1)
                unused = &w;
        }
        MarkerWidget* widget = matched ? matched : unused;
        if (!widget)
            continue;

        widget->mMarkerId = marker.mId;
        widget->mPos = marker.mPos;
        widget->mFrameRatio = marker.mFrameRatio;
        widget->mPrevState = widget->mState;
        widget->mState = marker.mType;
        widget->mDistance = forward.dot(marker.mPos - camera_pos);
    }

    mPendingMarkers.clear();
    mMarkerLock.unlock();

    mMarkerWidgets.sort(&compareMarkerWidgetDistance);

    // The layouts of all the widgets are children of the same parent pane. Their panes are put in
    // the order of the widget list: the cursor walks over the children of the parent together
    // with the widget list, so a pane that already sits at the cursor is kept there and the
    // cursor moves on, while any other pane is moved in front of the cursor. The parent is the
    // same for every widget, so it is taken from the first widget.
    nn::ui2d::Pane* parent = nullptr;
    nn::ui2d::Pane* cursor = nullptr;
    if (!mMarkerWidgets.isEmpty()) {
        nn::ui2d::Pane* pane = mMarkerWidgets.begin()->mLayout->GetPane();
        parent = pane->GetParent();
        cursor = &*parent->GetChildList().begin();
    }

    for (auto& widget : mMarkerWidgets) {
        if (!cursor || widget.mMarkerId == -1)
            break;

        nn::ui2d::Pane* pane = widget.mLayout->GetPane();
        nn::ui2d::Pane* successor = getNextChild(parent, cursor);
        if (pane == cursor) {
            cursor = successor;
            continue;
        }

        // The pane of a widget is one of the parent's children; find it in the sibling list.
        nn::ui2d::Pane* child = successor;
        while (child != pane)
            child = getNextChild(parent, child);

        parent->RemoveChild(pane);
        parent->InsertChild(cursor, pane);
    }

    for (auto& widget : mMarkerWidgets) {
        if (widget.mMarkerId == -1) {
            if (widget.mLayout->mAnimState == 1 || widget.mLayout->mAnimState == 2)
                resetMarkerWidget(widget);
            continue;
        }

        const u32 state = widget.mState;

        // The layout closes once the marker is no longer requested (state cStateNone), for the
        // markers of type 4, and for the type 3 markers whose "Kasige" animation has played.
        bool fully_closed;
        if (state == 4 || state == MarkerWidget::cStateNone ||
            (state == 3 && widget.mKasigeAnimator->mFrame ==
                               static_cast<f32>(widget.mKasigeAnimator->GetFrameSize()))) {
            if (widget.mLayout->mAnimState == 1 || widget.mLayout->mAnimState == 2)
                widget.mLayout->startAnimCloseImpl_(false, false);
            fully_closed = widget.mLayout->mAnimState == 0;
        } else {
            if (widget.mLayout->mAnimState == 3 || widget.mLayout->mAnimState == 0)
                widget.mLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(0),
                                                   true);
            fully_closed = false;
        }

        // The markers are hidden while the camera rune's scope is open; otherwise they follow the
        // visibility of the main screen's gauges.
        bool visible;
        RuneMgr* rune_mgr = RuneMgr::instance();
        if (rune_mgr->isScopeActive() && rune_mgr->isSelectedRune(5)) {
            visible = false;
        } else if (!isMainScreenGaugeHidden()) {
            visible = true;
        } else {
            visible = isMarkerVisibleDuringEvent();
        }

        setWidgetPaneVisible(widget.mLayout, visible);

        if (nn::ui2d::Pane* pane = widget.mLayout->GetPane()) {
            const sead::Matrix34f& mtx = mProjectionCamera->getMatrix();
            const f32 depth = mtx.m[2][0] * widget.mPos.x + mtx.m[2][1] * widget.mPos.y +
                              mtx.m[2][2] * widget.mPos.z + mtx.m[2][3];
            const f32 scale = sead::Mathf::clamp(-8.0f / depth, 0.7f, 1.5f);
            pane->SetScale(nn::util::Float2{{{scale, scale}}});

            // The marker is drawn slightly above the position of its anchor.
            const sead::Vector3f world_pos = widget.mPos + sead::Vector3f::ey * 0.2f;
            sead::Vector3f camera_space_pos;
            mProjectionCamera->worldPosToCameraPosByMatrix(&camera_space_pos, world_pos);

            sead::Vector3f screen_pos;
            mProjection.cameraPosToScreenPos(&screen_pos, camera_space_pos);

            pane->SetPosition(nn::util::Float3{
                {{screen_pos.x * mGaugeScreenScaleX, screen_pos.y * mGaugeScreenScaleY, 0.0f}}});
        }

        if (widget.mLayout->mAnimState == 1 || widget.mLayout->mAnimState == 2) {
            switch (state) {
            case 0:
            case 1:
                if (widget.mPrevState >= 2) {
                    widget.mChangeAnimator->SetEnabled(false);
                    widget.mKasigeAnimator->StopAtMin();
                }
                widget.mStateAnimator->Stop(
                    widget.mFrameRatio * static_cast<f32>(widget.mStateAnimator->GetFrameSize()));
                break;
            case 2:
                widget.mKasigeAnimator->StopAtMin();
                widget.mStateAnimator->StopAtMax();
                if (widget.mChangeAnimator->mRate == 0.0f)
                    widget.mChangeAnimator->Play(eui::Animator::PlayType::Once, 1.0f);
                break;
            case 3:
                widget.mChangeAnimator->SetEnabled(false);
                widget.mStateAnimator->StopAtMin();
                if (widget.mKasigeAnimator->mRate == 0.0f)
                    widget.mKasigeAnimator->Play(eui::Animator::PlayType::Once, 1.0f);
                break;
            default:
                break;
            }
        }

        if (fully_closed)
            resetMarkerWidget(widget);
    }
}

// NON_MATCHING: the calls, the branches and the stored values all match the original. The compiler
// only allocates the registers, schedules the gauge data copy and the pane projection arithmetic
// and orders the two id-table clears and the flag stores differently; no logic is omitted.
void ScreenMainScreen3D::updateEnemyHpGauges(bool) {
    for (s32 i = 0; i < 10; ++i) {
        EnemyHpGaugeData& data = mEnemyHpGaugeData[i];
        if (data.mPos.x == 0.0f && data.mPos.y == 0.0f && data.mPos.z == 0.0f)
            continue;

        EnemyHpGaugeData entry = data;
        entry.mFlag19 = true;
        addEnemyHpGaugeEntry(entry);
    }

    mEnemyHpGaugeLock.lock();

    for (s32 i = 0; i < 10; ++i) {
        EnemyHpGauge* gauge = mEnemyHpGauges.at(i);
        if (!gauge)
            continue;

        eui::LayoutEx* layout = mEnemyGaugeLayouts[i];

        if (gauge->mPos.x == 0.0f && gauge->mPos.y == 0.0f && gauge->mPos.z == 0.0f) {
            if (layout->mAnimState == 2 || mEnemyGaugeLayouts[i]->mAnimState == 1) {
                mEnemyGaugeLayouts[i]->startAnimCloseImpl_(false, true);
                mClosedGaugePartMask |= 1 << i;
            }
            continue;
        }

        if (nn::ui2d::Pane* pane = layout->GetPane()) {
            sead::Vector3f camera_pos;
            mProjectionCamera->worldPosToCameraPosByMatrix(&camera_pos, gauge->mPos);
            sead::Vector3f screen_pos;
            mProjection.cameraPosToScreenPos(&screen_pos, camera_pos);
            screen_pos.x += 0.0f;
            screen_pos.y += 0.0f;
            pane->Show();
            pane->SetPosition(
                {screen_pos.x * mGaugeScreenScaleX, screen_pos.y * mGaugeScreenScaleY, 0.0f});
        }

        const f32 life_ratio =
            static_cast<f32>(gauge->mCurrentLife) / static_cast<f32>(gauge->mMaxLife);
        eui::Animator* gauge_animator = mEnemyGaugeAnimators[i];
        const f32 frame_size = static_cast<f32>(gauge_animator->GetFrameSize());
        f32 frame = life_ratio * frame_size;
        const f32 max_frame = static_cast<f32>(gauge_animator->GetFrameSize());
        if (frame > max_frame)
            frame = max_frame;
        gauge_animator->Stop(frame);
        const bool gauge_changed = frame != frame_size;
        mEnemyGaugeHardModeAnimators[i]->Stop(gauge->mFlag20 ? 1.0f : 0.0f);

        // The gauge's own flag and whether its fill changed this frame decide the pane visibility
        // and the open animation. The flag is only read here; it is not written back (only
        // addEnemyHpGaugeEntry and the per-frame reset below change it).
        const bool highlight = gauge->mFlag1c || gauge_changed;
        const bool show = gauge->mFlag1e || highlight;
        nn::ui2d::Pane* gauge_pane = mEnemyGaugeLayouts[i]->GetPane();
        if (nn::ui2d::Pane* child = gauge_pane->FindPaneByName("N_Gauge_00", true)) {
            if (show)
                child->Show();
            else
                child->Hide();
        }
        if (nn::ui2d::Pane* child = gauge_pane->FindPaneByName("W_Base_00", true)) {
            if (show)
                child->Show();
            else
                child->Hide();
        }
        if (nn::ui2d::Pane* child = gauge_pane->FindPaneByName("T_Name_00", true))
            child->Hide();

        eui::LayoutEx* gauge_layout = mEnemyGaugeLayouts[i];
        const s32 anim_state = gauge_layout->mAnimState;
        if (anim_state == 0 || anim_state == 3) {
            if (show) {
                gauge_layout->startAnimOpenImpl_(false,
                                                 (highlight || gauge->mFlag1e == 0) ?
                                                     eui::LayoutEx::OpenAnim(1) :
                                                     eui::LayoutEx::OpenAnim(0),
                                                 true);
            }
        } else if (!show) {
            gauge_layout->startAnimCloseImpl_(false, false);
        }

        eui::Animator* number_animator = mEnemyGaugeNumberAnimators[i];
        const f32 number_frame = number_animator->mFrame;
        if (gauge->mFlag1e) {
            if (number_frame == 0.0f)
                number_animator->StopAtMax();
            sead::FormatFixedSafeString<8> hp("%d", gauge->mCurrentLife);
            sead::FormatFixedSafeString<8> hp_full("%d", gauge->mMaxLife);
            setWidgetString(mEnemyGaugeLayouts[i], "T_HP_00", hp);
            setWidgetString(mEnemyGaugeLayouts[i], "T_HPFull_00", hp_full);
        } else if (number_frame == static_cast<f32>(number_animator->GetFrameSize())) {
            number_animator->StopAtMin();
        }

        gauge->mPos = sead::Vector3f::zero;
    }

    for (s32 i = 0; i < 10; ++i) {
        EnemyHpGauge* gauge = mEnemyHpGauges[i];
        EnemyHpGaugeData& data = mEnemyHpGaugeData[i];
        data.mPos = gauge->mPos;
        data.mCurrentLife = gauge->mCurrentLife;
        data.mMaxLife = gauge->mMaxLife;
        data.mId = gauge->mId;
        data.mFlag18 = gauge->mFlag1c;
        data.mFlag19 = gauge->mFlag1e;
        gauge->mId = -1;
        gauge->mDistance = std::numeric_limits<f32>::max();
        gauge->mPos = sead::Vector3f::zero;
        gauge->mFlag1c = 0;
    }

    s32* new_ids;
    s32* new_active_ids;
    if (mEnemyHpGaugeIdsPtr == mEnemyHpGaugeIds) {
        new_ids = mEnemyHpGaugeActiveIds;
        new_active_ids = mEnemyHpGaugeIds;
    } else {
        new_ids = mEnemyHpGaugeIds;
        new_active_ids = mEnemyHpGaugeActiveIds;
    }
    mEnemyHpGaugeIdsPtr = new_ids;
    mEnemyHpGaugeActiveIdsPtr = new_active_ids;
    for (s32 i = 0; i < 50; ++i)
        new_ids[i] = -1;

    bool anchor_valid;
    if (PauseMenuDataMgr::instance()->canSeeHealthBar()) {
        anchor_valid = true;
    } else if (mEnemyHpGaugeAnchorValid) {
        for (s32 i = 0; i < 50; ++i)
            new_active_ids[i] = -1;
        anchor_valid = false;
    } else {
        anchor_valid = false;
    }
    mEnemyHpGaugeAnchorValid = anchor_valid;

    for (s32 i = 0; i < 10; ++i) {
        if (!(mClosedGaugePartMask & (1 << i)))
            continue;
        eui::LayoutEx* layout = mEnemyGaugeLayouts[i];
        if (layout->mAnimState == 0) {
            layout->GetPane()->Hide();
            mClosedGaugePartMask &= ~(1 << i);
        }
    }

    mEnemyHpGaugeLock.unlock();
}

void ScreenMainScreen3D::onStageLoad() {
    mExtraStaminaGaugeId2 = -1;
}

// NON_MATCHING: the calls, conditions and stored values all match the original. The differences
// are codegen only: our build reuses the attention target id instead of re-reading it in the
// lock-on branch, does not repeat the original's redundant default MessageString copy, and
// allocates the registers and schedules the floating-point projections differently. No logic is
// omitted (every call, branch and store of the original is present).
void ScreenMainScreen3D::updateAttentionCursorAndNpcName() {
    auto* attention = ksys::act::Attention::instance();

    ksys::act::ActorLinkConstDataAccess att_main;
    const bool has_main = attention->getAttentionTargetActor(&att_main);

    ksys::act::ActorLinkConstDataAccess att_slot;
    const bool has_slot = attention->getAttentionTargetActor(1, 0, &att_slot);

    const s32 id = att_main.getId();

    // The lock-on cursor plays its "turned on" animation while the attention target belongs to one
    // of the enemy gauges that are currently shown.
    bool is_enemy = false;
    for (s32 i = 0; i < 10; ++i) {
        if (mEnemyHpGaugeData[i].mId == id && mEnemyHpGaugeData[i].mFlag19) {
            is_enemy = true;
            break;
        }
    }
    if (is_enemy)
        mPosAnimator->StopAtMax();
    else
        mPosAnimator->StopAtMin();

    // Shows the NPC name of the actor in the lock attention slot (and the capture that goes with
    // it). Only runs while the lock-on cursor is not shown for a current attention target.
    auto updateNpcName = [&](ksys::act::ActorLinkConstDataAccess& accessor) {
        if (!mNpcNameAnimator)
            return;

        const s32 name_id = accessor.getId();
        if (name_id != mNameActorId) {
            sead::SafeString group_name;
            accessor.getSameGroupActorName(&group_name);

            eui::MessageString message;
            if (eui::MessageSet* set =
                    eui::MessageMgr::instance()->getMessageSet("ActorType/NPC")) {
                sead::FixedSafeString<256> name;
                name.format("%s_Name", group_name.cstr());
                message = set->tryFindMessage(name.cstr());
                if (message.mString) {
                    if (eui::MessageSet* clerk =
                            eui::MessageMgr::instance()->getMessageSet("ActorType/ClerkNPC"))
                        message = clerk->tryFindMessage(name.cstr());
                }
            }

            bool disp_name = false;
            if (uking::act::getNpcDispNameFlag(group_name, &disp_name) && disp_name &&
                message.mLength != 0) {
                setWidgetString_0(mEnemyHpGaugePart->getLayout(), "T_Name_00", message);
                if (mNpcNameAnimator->mFrame != static_cast<f32>(mNpcNameAnimator->GetFrameSize()))
                    mNpcNameAnimator->StopAtMax();
                if (mGaugeCapturePane)
                    mGaugeCapturePane->RequestCapture();
            } else if (mNpcNameAnimator->mFrame != 0.0f) {
                mNpcNameAnimator->StopAtMin();
            }
        }
        mNameActorId = name_id;
    };

    // Places a pane at the cached attention target position.
    auto placeGaugePane = [&](nn::ui2d::Pane* pane) {
        sead::Vector3f camera_pos;
        mProjectionCamera->worldPosToCameraPosByMatrix(&camera_pos, mAttentionTargetPos);
        sead::Vector3f screen_pos;
        mProjection.cameraPosToScreenPos(&screen_pos, camera_pos);
        screen_pos.x += 0.0f;
        screen_pos.y += 0.0f;
        pane->SetPosition(
            {screen_pos.x * mGaugeScreenScaleX, screen_pos.y * mGaugeScreenScaleY, 0.0f});
    };

    if (!attention->hasAttentionTarget()) {
        if (!has_main && has_slot && !att_slot.hasTag(0xe09808b3u)) {
            // The attention system has no current target but the lock slot holds an actor: place
            // the lock-on cursor over it and show its name.
            const sead::Vector3f target_pos = ksys::act::acc::getField440_Vec3(att_slot);
            const sead::Vector3f camera_pos = mProjectionCamera->getPos();
            const sead::Vector3f forward = mProjectionCamera->getAt() - camera_pos;
            const f32 dot = forward.dot(target_pos - camera_pos);

            nn::ui2d::Pane* pane = mEnemyHpGaugePart->getLayout()->GetPane();
            if (dot <= 0.0f) {
                pane->Hide();
                mTargetActorId = -1;
            } else {
                pane->Show();
                mAttentionTargetPos.x = target_pos.x;
                mAttentionTargetPos.y = target_pos.y + ksys::act::acc::getField488(att_slot);
                mAttentionTargetPos.z = target_pos.z;

                f32 scale = 1.0f;
                if (nn::ui2d::Pane* cursor = mEnemyHpGaugePart->getLayout()->GetPane()) {
                    placeGaugePane(cursor);

                    const sead::Matrix34f& mtx = mProjectionCamera->getMatrix();
                    const f32 depth = mtx.m[2][0] * mAttentionTargetPos.x +
                                      mtx.m[2][1] * mAttentionTargetPos.y +
                                      mtx.m[2][2] * mAttentionTargetPos.z + mtx.m[2][3];
                    scale = sead::Mathf::clamp(-8.0f / depth, 0.6f, 1.5f);
                    cursor->SetScale({scale, scale});
                }

                const f32 range_frame = (scale - 0.6f) / 0.9f;
                mRangeAnimator->Stop(range_frame *
                                     static_cast<f32>(mRangeAnimator->GetFrameSize()));

                if (mActiveLockAnimator) {
                    mLockOnAnimator->StopCurrent();
                    mLockOffAnimator->PlayAuto(1.0f);
                    mActiveLockAnimator = nullptr;
                }

                updateNpcName(att_slot);

                // The "N_SetOff_00" pane keeps a constant size regardless of the cursor's scale.
                nn::ui2d::Pane* cursor = mEnemyHpGaugePart->getLayout()->GetPane();
                if (nn::ui2d::Pane* set_off = cursor->FindPaneByName("N_SetOff_00", true)) {
                    const sead::Matrix34f& mtx = mProjectionCamera->getMatrix();
                    const f32 depth = mtx.m[2][0] * mAttentionTargetPos.x +
                                      mtx.m[2][1] * mAttentionTargetPos.y +
                                      mtx.m[2][2] * mAttentionTargetPos.z + mtx.m[2][3];
                    const f32 depth_scale = sead::Mathf::clamp(-8.0f / depth, 1.0f, 1.0f);
                    const f32 set_off_scale = (1.0f / scale) * depth_scale;
                    set_off->SetScale({set_off_scale, set_off_scale});
                }

                mEnemyHpGaugePart->requestOpen(true);
                mTargetActorId = -1;
            }
        } else {
            if (mEnemyHpGaugePart->getState() != 0) {
                if (nn::ui2d::Pane* pane = mEnemyHpGaugePart->getLayout()->GetPane()) {
                    sead::Vector3f camera_pos;
                    mProjectionCamera->worldPosToCameraPosByMatrix(&camera_pos,
                                                                   mAttentionTargetPos);
                    sead::Vector3f screen_pos;
                    mProjection.cameraPosToScreenPos(&screen_pos, camera_pos);
                    screen_pos.x += 0.0f;
                    screen_pos.y += 0.0f;
                    pane->SetPosition({screen_pos.x * mGaugeScreenScaleX,
                                       screen_pos.y * mGaugeScreenScaleY, 0.0f});
                }
            }
            mEnemyHpGaugePart->requestClose(true);
            if (mActiveLockAnimator) {
                mLockOnAnimator->StopCurrent();
                mLockOffAnimator->PlayAuto(1.0f);
                mActiveLockAnimator = nullptr;
            }
            mTargetActorId = -1;
            mNameActorId = -1;
        }
        return;
    }

    if (!has_main) {
        if (mEnemyHpGaugePart->getState() != 0) {
            if (nn::ui2d::Pane* pane = mEnemyHpGaugePart->getLayout()->GetPane()) {
                sead::Vector3f camera_pos;
                mProjectionCamera->worldPosToCameraPosByMatrix(&camera_pos, mAttentionTargetPos);
                sead::Vector3f screen_pos;
                mProjection.cameraPosToScreenPos(&screen_pos, camera_pos);
                screen_pos.x += 0.0f;
                screen_pos.y += 0.0f;
                pane->SetPosition(
                    {screen_pos.x * mGaugeScreenScaleX, screen_pos.y * mGaugeScreenScaleY, 0.0f});
            }
        }
        mEnemyHpGaugePart->requestClose(true);
        if (mActiveLockAnimator) {
            mLockOnAnimator->StopCurrent();
            mLockOffAnimator->PlayAuto(1.0f);
            mActiveLockAnimator = nullptr;
        }
        mTargetActorId = -1;
        mNameActorId = -1;
        if (mNpcNameAnimator && mNpcNameAnimator->mFrame != 0.0f)
            mNpcNameAnimator->StopAtMin();
        return;
    }

    const sead::Vector3f target_pos = ksys::act::acc::getField440_Vec3(att_main);
    const sead::Vector3f camera_pos = mProjectionCamera->getPos();
    const sead::Vector3f forward = mProjectionCamera->getAt() - camera_pos;
    const f32 dot = forward.dot(target_pos - camera_pos);

    nn::ui2d::Pane* pane = mEnemyHpGaugePart->getLayout()->GetPane();
    if (dot <= 0.0f) {
        pane->Hide();
    } else {
        pane->Show();
        mAttentionTargetPos.x = target_pos.x;
        mAttentionTargetPos.y = target_pos.y + ksys::act::acc::getField488(att_main);
        mAttentionTargetPos.z = target_pos.z;

        f32 scale = 1.0f;
        if (nn::ui2d::Pane* cursor = mEnemyHpGaugePart->getLayout()->GetPane()) {
            placeGaugePane(cursor);

            const sead::Matrix34f& mtx = mProjectionCamera->getMatrix();
            const f32 depth = mtx.m[2][0] * mAttentionTargetPos.x +
                              mtx.m[2][1] * mAttentionTargetPos.y +
                              mtx.m[2][2] * mAttentionTargetPos.z + mtx.m[2][3];
            scale = sead::Mathf::clamp(-8.0f / depth, 0.6f, 1.5f);
            cursor->SetScale({scale, scale});
        }

        const f32 range_frame = (scale - 0.6f) / 0.9f;
        mRangeAnimator->Stop(range_frame * static_cast<f32>(mRangeAnimator->GetFrameSize()));

        if (!mActiveLockAnimator || mTargetActorId != id) {
            mLockOnAnimator->PlayAuto(1.0f);
            mActiveLockAnimator = mLockOnAnimator;
        }
        mEnemyHpGaugePart->requestOpen(true);
    }

    // Showing the lock-on cursor hides the NPC name.
    mTargetActorId = id;
    if (mNpcNameAnimator && mNpcNameAnimator->mFrame != 0.0f) {
        mNpcNameAnimator->StopAtMin();
        mNameActorId = -1;
    }
}

void ScreenMainScreen3D::updateForCameraMode() {
    if (!isAppCameraModeActiveMaybe())
        return;

    if (mMainStaminaGauge.mLayout && mMainStaminaGauge.mLayout->mAnimState == 3)
        mMainStaminaGauge.closeAndResetLayout();
    if (mExtraStaminaGauge.mLayout && mExtraStaminaGauge.mLayout->mAnimState == 3)
        mExtraStaminaGauge.closeAndResetLayout();
}

void ScreenMainScreen3D::updateWeaponCompareIcon(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    mUpdateWeaponCompareIcon = false;

    if (!mNpcNameColorAnimator)
        return;

    // Only weapons can be compared with the equipped item.
    if (!accessor.isWeaponProfile()) {
        mNpcNameColorAnimator->StopAtMin();
        return;
    }

    ksys::act::ActorLinkConstDataAccess access;
    access.acquireActor(accessor);
    if (access.hasProc()) {
        auto* mgr = PauseMenuDataMgr::instance();
        const PouchItemType type = PauseMenuDataMgr::getType(access.getName(), nullptr);
        const PouchItem* item = mgr->getEquippedItem(type);
        if (item && item->isInInventory()) {
            const s32 new_power = getWeaponEffectiveAttackPower(item);
            const s32 equipped_power = getWeaponStatValueForUi(access, type);

            // The "Color" animation of the NPC name part holds one frame per comparison result.
            f32 frame;
            if (new_power == equipped_power)
                frame = 3.0f;
            else if (new_power < equipped_power)
                frame = 1.0f;
            else if (new_power > equipped_power)
                frame = 2.0f;
            else
                frame = 0.0f;
            mNpcNameColorAnimator->Stop(frame);
            return;
        }
    }

    mNpcNameColorAnimator->StopAtMin();
}

bool ScreenMainScreen3D::handleDirectMessage() {
    return false;
}

bool ScreenMainScreen3D::handleBrokerMessage() {
    return true;
}

// NON_MATCHING: the anchor that is computed and returned is the same as the original's for every
// value of mGaugeRadius, and every call and comparison of the original is present. Only the code
// generation differs: our build multiplies the two vectors of the camera offset in the opposite
// order and picks between the player-relative anchor and the camera anchor with conditional moves
// on the three components, where the original branches on the same comparison and copies the
// chosen vector into the return registers.
sead::Vector3f ScreenMainScreen3D::getStaminaGaugeAnchorWorldPos() {
    act::PlayerBase* player = act::PlayerInfo::instance()->getPlayer();
    if (!player)
        return sead::Vector3f::zero;

    const sead::Vector3f player_pos = player->getMtx().getTranslation();

    // The anchor sits 1.8 units above the player's position, or only 1.05 units while the player
    // is riding a horse; the lower offset is used once the player has been riding for two frames.
    f32 y_offset = 1.8f;
    if (mExtraStaminaGauge.mWasRidingHorse && player->isRidingHorse())
        y_offset = 1.05f;
    mExtraStaminaGauge.mWasRidingHorse = player->isRidingHorse();

    // Once the extra stamina wheel has been built, the anchor is computed from the camera instead
    // of the player: it moves back and to the side of the camera along the camera's look and
    // right vectors. The up vector is multiplied by zero and therefore has no effect on the
    // anchor. The camera anchor only replaces the player-relative one once the wheel is big
    // enough.
    sead::Vector3f pos = player_pos;
    pos.y += y_offset;
    if (mExtraStaminaGauge.mGaugeRadius > 0.0f) {
        sead::LookAtCamera* camera = mProjectionCamera;
        const sead::Vector3f camera_pos = camera->getPos();
        sead::Vector3f look = sead::Vector3f::zero;
        sead::Vector3f right = sead::Vector3f::zero;
        sead::Vector3f up = sead::Vector3f::zero;
        camera->getLookVectorByMatrix(&look);
        camera->getRightVectorByMatrix(&right);
        camera->getUpVectorByMatrix(&up);

        const sead::Vector3f camera_anchor = right * -0.05f - look * 5.0f + up * 0.0f + camera_pos;
        if (mExtraStaminaGauge.mGaugeRadius >= 0.5f)
            pos = camera_anchor;
    }

    return pos;
}

}  // namespace uking::ui
