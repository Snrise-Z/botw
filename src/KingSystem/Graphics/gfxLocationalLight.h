#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// Base class for the point lights that are placed at locations in the world.
class LocationalLight {
    SEAD_RTTI_BASE(LocationalLight)
public:
    LocationalLight();
    virtual ~LocationalLight();

private:
    sead::CriticalSection mCS;  // 0x08
    u32 _48;                    // 0x48
    void* _50;                  // 0x50
    u16 _58;                    // 0x58
    u16 _5a;                    // 0x5a
};
KSYS_CHECK_SIZE_NX150(LocationalLight, 0x60);

inline LocationalLight::LocationalLight() : _48(0), _50(nullptr), _58(0xffff), _5a(0xffff) {}

inline LocationalLight::~LocationalLight() = default;

}  // namespace ksys::gfx
