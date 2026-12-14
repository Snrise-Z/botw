#pragma once

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/UI/uiScreenEx.h"

namespace uking::ui {

/// The full-screen map app. Not decompiled yet; only the interface needed by map markers is
/// declared here.
class ScreenAppMap : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenAppMap, ScreenEx)
public:
    bool isPosWithinMapRadius(const sead::Vector3f& pos) const;

    /// @return whether the map's dynamic picture texture has finished loading.
    bool isPictureReleased() const;
};

}  // namespace uking::ui
