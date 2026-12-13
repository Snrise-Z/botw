#pragma once

#include <container/seadPtrArray.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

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

}  // namespace ksys::gfx
