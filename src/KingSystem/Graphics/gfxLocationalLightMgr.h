#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

class LocationalLight;

/// A list of lights tracked by the manager.
///
/// The manager keeps several of these (one per light kind); only the one the locational light
/// classes use is modelled here.
class LocationalLightList {
private:
    sead::CriticalSection mCS;             // 0x00
    sead::PtrArrayImpl _40;                // 0x40
    sead::PtrArrayImpl mFreeLights;        // 0x50
    sead::PtrArrayImpl mRegisteredLights;  // 0x60
    sead::PtrArrayImpl _70;                // 0x70
    void* _80;                             // 0x80
};
KSYS_CHECK_SIZE_NX150(LocationalLightList, 0x88);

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
