#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Manages the map app's data (map markers, actor icons and map state).
/// Not decompiled yet; only the members used by other decompiled code are modeled here.
class MapAppDataMgr {
    SEAD_SINGLETON_DISPOSER(MapAppDataMgr)
public:
    virtual ~MapAppDataMgr();

    /// The Sheikah Sensor's current search mode.
    s32 getSheikSensorSearchMode() const { return mSheikSensorSearchMode; }

private:
    u8 _28[0x38a8 - 0x28];

    s32 mSheikSensorSearchMode;  // 0x38a8

    u8 _38ac[0x3920 - 0x38ac];
};
KSYS_CHECK_SIZE_NX150(MapAppDataMgr, 0x3920);

}  // namespace uking::ui
