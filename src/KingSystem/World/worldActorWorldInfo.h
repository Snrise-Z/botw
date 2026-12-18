#pragma once

#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>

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
    sead::BitFlag16 mFlags;                              // 0x08
    sead::BitFlag8 mStateFlags;                          // 0x0a
    u8 _0b;                                              // 0x0b
    u32 _0c;                                             // 0x0c
    chm::EnvInfo mEnvInfo;                               // 0x10
    phys::RayCastForRequest* mRayCast = nullptr;         // 0x38
    f32 mWindPower = 0.0f;                               // 0x40
    sead::Vector3f mWindDirection = sead::Vector3f::ez;  // 0x44
    VFRValue mTemperature;                               // 0x50
    sead::Vector3f mPosition = sead::Vector3f::zero;     // 0x5c
    f32 mScale = 0.0f;                                   // 0x68
    f32 mTemperatureLow = 0.0f;                          // 0x6c
    f32 mTemperatureHigh = 0.0f;                         // 0x70
    f32 mCurrentTemperature = 23.0f;                     // 0x74
    u8 mRayCastCount = 0;                                // 0x78
    u8 mTemperatureTimer = 0;                            // 0x79
    u8 mTemperatureReset = 1;                            // 0x7a
    u8 mOutdoor = 0;                                     // 0x7b
    u32 _7c;                                             // 0x7c

public:
    /// Whether the actor and/or the player are currently indoors.
    sead::BitFlag8& getStateFlags() { return mStateFlags; }
    const sead::BitFlag8& getStateFlags() const { return mStateFlags; }
};
KSYS_CHECK_SIZE_NX150(ActorWorldInfo, 0x80);

}  // namespace world
}  // namespace ksys
