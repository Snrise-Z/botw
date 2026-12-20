#include "Game/UI/uiScreenMainScreen3D.h"

#include <gfx/seadCamera.h>
#include <math/seadVector.h>

#include "Game/UI/uiManager.h"
#include "KingSystem/Camera/CameraMgr.h"

namespace uking::ui {

static const sead::SafeString sLayoutName("MainScreen3D_00");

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

}  // namespace uking::ui
