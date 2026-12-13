#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Graphics/gfxLocationalLightList.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

class LocationalLight;

/// Manager for the lights that are placed in the world.
///
/// Only the part the locational light classes need is modelled here; the rest
/// of the class is still being decompiled.
class LocationalLightMgr {
public:
    virtual ~LocationalLightMgr();

    /// Unregisters a light of any locational light type.
    void removeLight(LocationalLight* light);

    /// Returns the list the locational lights register themselves with.
    LocationalLightList& getList() { return mList; }

private:
    u8 _08[0x530];              // 0x08 (members not decompiled yet)
    LocationalLightList mList;  // 0x538
};

}  // namespace ksys::gfx
