#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

class LocationalLight;
class LocationalLightDepthCube;

/// Manager for the lights that are placed in the world.
///
/// Only the parts the locational light classes need are modelled here; the rest
/// of the class is still being decompiled.
class LocationalLightMgr {
public:
    virtual ~LocationalLightMgr();

    /// Unregisters a light of any locational light type.
    void removeLight(LocationalLight* light);

    /// The list that tracks the depth cubes belonging to point lights.
    class DepthCubeList {
    public:
        void remove(LocationalLightDepthCube* cube);
    };

    u8 _08[0x530];                 // 0x08 (members not decompiled yet)
    DepthCubeList mDepthCubeList;  // 0x538
};

}  // namespace ksys::gfx
