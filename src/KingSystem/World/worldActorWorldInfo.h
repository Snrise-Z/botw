#pragma once

#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>

#include "KingSystem/Chemical/chmEnvInfo.h"
#include "KingSystem/System/VFRValue.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {

namespace phys {
class RayCastForRequest;
}

namespace world {

/// Per-actor world state: environment info, wind, temperature and the raycast used to check
/// whether the actor is outdoors.
class ActorWorldInfo : public sead::hostio::Node {
public:
    ActorWorldInfo();
    virtual ~ActorWorldInfo();

private:
    u16 mFlags = 0;                                      // 0x08
    u8 _0a = 0;                                          // 0x0a
    u8 _0b;                                              // 0x0b
    u32 _0c;                                             // 0x0c
    chm::EnvInfo mEnvInfo;                               // 0x10
    phys::RayCastForRequest* mRayCast = nullptr;         // 0x38
    f32 mWindPower = 0.0f;                               // 0x40
    sead::Vector3f mWindDirection = sead::Vector3f::ez;  // 0x44
    VFRValue mTemperature;                               // 0x50
    u32 _5c = 0;                                         // 0x5c
    f32 mHeight = 0.0f;                                  // 0x60
    u32 _64 = 0;                                         // 0x64
    u32 _68 = 0;                                         // 0x68
    f32 _6c = 0.0f;                                      // 0x6c
    f32 _70 = 0.0f;                                      // 0x70
    f32 _74 = 23.0f;                                     // 0x74
    u8 _78 = 0;                                          // 0x78
    u8 _79 = 0;                                          // 0x79
    u16 _7a = 1;                                         // 0x7a
    u32 _7c;                                             // 0x7c
};
KSYS_CHECK_SIZE_NX150(ActorWorldInfo, 0x80);

}  // namespace world
}  // namespace ksys
