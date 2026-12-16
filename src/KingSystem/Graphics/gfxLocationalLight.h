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
    // Bit 0 marks the light as active; it gates the per-light virtual callback.
    u32 mFlags;                // 0x48
    LocationalLightMgr* mMgr;  // 0x50
    u16 mVisibleFlags;         // 0x58
    u16 mVisibleFlagsApplied;  // 0x5a (per-view visibility bits used when drawing)
};
KSYS_CHECK_SIZE_NX150(LocationalLight, 0x60);

inline LocationalLight::LocationalLight()
    : mFlags(0), mMgr(nullptr), mVisibleFlags(0xffff), mVisibleFlagsApplied(0xffff) {}

inline LocationalLight::~LocationalLight() = default;

/// Removes a light from the manager's registration list.
///
/// This is a free function in the original; the list it receives is the manager's depth cube
/// list (LocationalLightMgr::getList() / mDepthCubes).
bool unregisterLocationalLight(void* list, void* light);

}  // namespace ksys::gfx
