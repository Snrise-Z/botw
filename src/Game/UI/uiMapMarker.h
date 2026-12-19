#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

class MapIconEntry;

/// Defaults the marker is reset to: a position far off the map.
extern sead::Vector3f sDefaultMarkerPos;
extern sead::Vector2f sDefaultMarkerScreenPos;

/// Cached from MapAppDataMgr::refreshMapIcons: whether the map demo's type is 0.
extern bool sIsMapDemoType0 __attribute__((visibility("hidden")));
/// Cached from MapAppDataMgr::refreshMapIcons: whether a map demo is active.
extern bool sIsMapDemoActive __attribute__((visibility("hidden")));

class MapMarker {
    SEAD_RTTI_BASE(MapMarker)
public:
    // NON_MATCHING: same reset values as the original, but the default positions are copied
    // element-wise and the stores are paired differently, so instruction selection differs.
    // Defined inline so that derived classes' deleting destructors can fold the base resets away,
    // matching the original's 4-byte delete thunks.
    virtual ~MapMarker() {
        mIconEntry = nullptr;
        mParent = nullptr;
        mScale = -1.0f;
        mKind = 0x2d;
        mIconKind = 0x19;
        mIconType = 0x21;
        mPos = sDefaultMarkerPos;
        mScreenPos = sDefaultMarkerScreenPos;
        mFlags = 0;
        mIndex = -1;
        mMapAreaNum = -1;
        mMapAreaName = nullptr;
    }

    virtual void resetState();
    virtual void refreshVisibilityOnFlagChange();
    virtual void refreshPos();
    virtual void refreshPosOnMap();
    virtual void refreshScreenPos();
    virtual void clearStateFlags();
    virtual s32 getKind();
    virtual void updateVisibility();
    virtual void updateVisibilityOnFlagChange();
    virtual void calcVisible();
    virtual void updatePos();
    virtual void updateFocus();
    virtual void updatePosOnMap();
    virtual void updateFocusOnMap();
    virtual void updateFocusInMapRadius();
    virtual void updateFocusInMapRect();
    virtual void updateScreenPos();
    virtual void applyFlag200State();
    virtual void detachIconEntry();
    virtual void setPos(const sead::Vector3f& pos);
    virtual void setFocused(bool focused);
    virtual void setVisible(bool visible);
    virtual void updateNameText();
    virtual void setVisibleFlag(bool visible);
    virtual void setFocusedFlag(bool focused);

    void setIconEntry(MapIconEntry* entry);
    void forceSetVisible(bool visible);
    void setFlag200AndQueueChange(bool value);

    /// Clamps the marker's screen position to the map's radius.
    void clampScreenPosToMapRadius();

    /// @return whether the marker uses the village icon.
    bool isVillageIcon() const;

    /// Changes the marker's kind. The marker is flagged as changed if the kind differs.
    void setKind(s32 kind) {
        if (kind != mKind) {
            mFlags |= 0x4000;
            mKind = kind;
        }
    }

    /// @return whether the marker's icon is neither the point guide nor the map name icon.
    bool isIconExceptPointGuideAndMapName() const;

    /// @return whether the marker's icon is a static location icon.
    bool isStaticLocationIcon() const;

    MapIconEntry* mIconEntry = nullptr;                   // 0x08
    eui::Animator* mParent = nullptr;                     // 0x10
    f32 mScale = -1.0f;                                   // 0x18
    s32 mKind = 0x2d;                                     // 0x1c
    s32 mIconKind = 0x19;                                 // 0x20
    u32 mIconType = 0x21;                                 // 0x24
    sead::Vector3f mPos = sDefaultMarkerPos;              // 0x28
    sead::Vector2f mScreenPos = sDefaultMarkerScreenPos;  // 0x34
    u32 mFlags = 0;                                       // 0x3c
    s32 mIndex = -1;                                      // 0x40
    s32 mMapAreaNum = -1;                                 // 0x44
    const char* mMapAreaName = nullptr;                   // 0x48
};
KSYS_CHECK_SIZE_NX150(MapMarker, 0x50);

}  // namespace uking::ui
