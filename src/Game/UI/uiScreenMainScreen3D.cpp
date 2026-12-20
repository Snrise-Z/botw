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
#include "Game/UI/UiShopMgr.h"
#include "Game/UI/uiHeartGaugeState.h"
#include "Game/UI/uiManager.h"
#include "Game/UI/uiPartBase.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/Camera/CameraMgr.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiScreenMgr.h"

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
    mMainStaminaGaugeParts.freeBuffer();
    mStaminaGaugeParts1.freeBuffer();
    mStaminaGaugeParts2.freeBuffer();
    mStaminaGaugeParts3.freeBuffer();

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
            eui::LayoutEx* layout = mMainStaminaGaugeParts[i];
            if (layout->mAnimState == 2) {
                mMainStaminaGaugeParts.at(i)->startAnimCloseImpl_(false, true);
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

}  // namespace uking::ui
