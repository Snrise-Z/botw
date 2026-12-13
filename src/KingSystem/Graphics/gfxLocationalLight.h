#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

class LocationalLightMgr;

/// Base class for the lights that are placed in the world through
/// ksys::gfx::LocationalLightMgr.
class LocationalLight {
    SEAD_RTTI_BASE(LocationalLight)
public:
    LocationalLight() : _48(0), mMgr(nullptr), _58(0xffff), _5a(0xffff) {}
    virtual ~LocationalLight();

protected:
    sead::CriticalSection mCS;  // 0x08
    u32 _48;                    // 0x48
    u32 _4c;                    // 0x4c
    LocationalLightMgr* mMgr;   // 0x50
    u16 _58;                    // 0x58
    u16 _5a;                    // 0x5a
};
KSYS_CHECK_SIZE_NX150(LocationalLight, 0x60);

// Defined inline (rather than in gfxLocationalLight.cpp) so that the derived light classes in
// other translation units can inline it, as the original does.
inline LocationalLight::~LocationalLight() = default;

/// Removes a light from the manager's registration list.
///
/// The manager and its list are not decompiled yet, so this is declared as a free function that
/// receives the list directly; the generated code is identical.
bool unregisterLocationalLight(void* list, void* light);

}  // namespace ksys::gfx
