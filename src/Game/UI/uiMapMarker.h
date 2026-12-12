#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/GameData/gdtFlagHandle.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

class MapIconEntry;

/// Placement data attached to a map marker.
struct MapMarkerData {
    u64 _0;                             // 0x00
    const char* mMessageKey;            // 0x08
    const char* mFlagName;              // 0x10
    ksys::gdt::FlagHandle mFlagHandle;  // 0x18
    s32 mVisibility;                    // 0x1c
    u8 _20[0x18];                       // 0x20
    sead::Vector3f mPos;                // 0x38
    u8 _44[0x4];                        // 0x44
    s32 mKind;                          // 0x48
};

class MapMarker {
    SEAD_RTTI_BASE(MapMarker)
public:
    virtual ~MapMarker();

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

    MapIconEntry* mIconEntry = nullptr;  // 0x08
    void* mParent = nullptr;             // 0x10
    f32 mScale = -1.0f;                  // 0x18
    s32 mKind = 0x2d;                    // 0x1c
    s32 mIconKind = 0x19;                // 0x20
    s32 mIconType = 0x21;                // 0x24
    sead::Vector3f mPos;                 // 0x28
    sead::Vector2f mScreenPos;           // 0x34
    u32 mFlags = 0;                      // 0x3c
    s32 mMapAreaNumPrev = -1;            // 0x40
    s32 mMapAreaNum = -1;                // 0x44
    const char* mMapAreaName = nullptr;  // 0x48
};
KSYS_CHECK_SIZE_NX150(MapMarker, 0x50);

class MapMarkerWithLocation : public MapMarker {
    SEAD_RTTI_OVERRIDE(MapMarkerWithLocation, MapMarker)
public:
    ~MapMarkerWithLocation() override;

    void resetState() override;
    void refreshVisibilityOnFlagChange() override;
    void clearStateFlags() override;
    void updateVisibility() override;
    void updateVisibilityOnFlagChange() override;
    void calcVisible() override;
    void detachIconEntry() override;
    void updateNameText() override;

    virtual void setData(MapMarkerData* data);
    virtual void resolveFlagHandles();
    virtual void initFlagStates();
    virtual void updateFlagStates();

    void setIconEntry(MapIconEntry* entry);

    MapIconEntry* mLocationIconEntry = nullptr;  // 0x50
    MapMarkerData* mData = nullptr;              // 0x58
    s32 mAreaVisibility = 0;                     // 0x60
};
KSYS_CHECK_SIZE_NX150(MapMarkerWithLocation, 0x68);

class MapMarkerDungeon : public MapMarkerWithLocation {
    SEAD_RTTI_OVERRIDE(MapMarkerDungeon, MapMarkerWithLocation)
public:
    ~MapMarkerDungeon() override;

    void clearStateFlags() override;
    void updateVisibility() override;
    void updateVisibilityOnFlagChange() override;
    void applyFlag200State() override;
    void setData(MapMarkerData* data) override;
    void resolveFlagHandles() override;
    void initFlagStates() override;
    void updateFlagStates() override;

    void parseDungeonName();
    bool isDungeonEntered() const;

    sead::SafeString mName;                                          // 0x68
    s32 mDungeonNum = -1;                                            // 0x78
    ksys::gdt::FlagHandle mOpenFlag = ksys::gdt::InvalidHandle;      // 0x7c
    ksys::gdt::FlagHandle mClearFlag = ksys::gdt::InvalidHandle;     // 0x80
    ksys::gdt::FlagHandle mTreasureFlag = ksys::gdt::InvalidHandle;  // 0x84
};
KSYS_CHECK_SIZE_NX150(MapMarkerDungeon, 0x88);

}  // namespace uking::ui
