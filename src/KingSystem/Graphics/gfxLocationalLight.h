#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

class LocationalLightMgr;

/// Base class for the lights that are placed in the world.
class LocationalLight {
    SEAD_RTTI_BASE(LocationalLight)
public:
    virtual ~LocationalLight() = default;

protected:
    sead::CriticalSection mCS;           // 0x08
    u32 mFlags = 0;                      // 0x48
    LocationalLightMgr* mMgr = nullptr;  // 0x50
    u16 _58 = 0xffff;                    // 0x58
    u16 _5a = 0xffff;                    // 0x5a
};
KSYS_CHECK_SIZE_NX150(LocationalLight, 0x60);

/// Removes a light from the manager's registration list.
///
/// The manager and its list are not decompiled yet, so this is declared as a free function that
/// receives the list directly; the generated code is identical.
bool unregisterLocationalLight(void* list, void* light);

}  // namespace ksys::gfx
