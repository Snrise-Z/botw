#pragma once

#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// Loads the "Static.mubin" resources for every map unit.
class MapStaticLoadMgr {
public:
    /// A map unit's static mubin: the map unit name and the resource handle for its mubin.
    struct MubinEntry {
        sead::FixedSafeString<64> mMapName;
        ksys::res::Handle mHandle;
    };
    KSYS_CHECK_SIZE_NX150(MubinEntry, 0xa8);

    static void loadStaticFiles(const sead::SafeString* map_names, s32 num_map_names,
                                sead::Heap* heap, void (*clear_skip_flag)(),
                                void (*load_ui_static_info)());
    static void requestStaticMubinLoads();

    /// @return The resource handle for the given map unit, or nullptr if it is not loaded.
    static ksys::res::Handle* getMapStaticMubin(const sead::SafeString& map_name);

private:
    static const sead::SafeString* sMapNames;
    static s32 sNumMapNames;
    static MubinEntry* sMubins;
    static bool sSkipFlag;
    static void (*sClearSkipFlag)();
    static void (*sLoadUiStaticInfo)();
};

}  // namespace uking
