#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

class LocationalLightMgr;

/// Base class for the point lights that are placed at locations in the world.
class LocationalLight {
    SEAD_RTTI_BASE(LocationalLight)
public:
    LocationalLight();
    virtual ~LocationalLight();

protected:
    sead::CriticalSection mCS;  // 0x08
    u32 _48;                    // 0x48
    LocationalLightMgr* mMgr;   // 0x50
    u16 _58;                    // 0x58
    u16 _5a;                    // 0x5a
};
KSYS_CHECK_SIZE_NX150(LocationalLight, 0x60);

inline LocationalLight::LocationalLight() : _48(0), mMgr(nullptr), _58(0xffff), _5a(0xffff) {}

inline LocationalLight::~LocationalLight() = default;

/// Removes a light from the manager's registration list.
///
/// This is a free function in the original; the list it receives is the manager's list at
/// LocationalLightMgr::mList.
bool unregisterLocationalLight(void* list, void* light);

}  // namespace ksys::gfx
