#pragma once

#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::chm {

/// Environment information (temperature, wind, ...) for a chemical world.
class EnvInfo : public sead::hostio::Node {
public:
    EnvInfo();
    virtual ~EnvInfo() = default;

private:
    u32 mFlags = 0;                                  // 0x08
    sead::Vector3f mWind = {30.0f, 0, 0};            // 0x0c
    sead::Vector3f mDirection = sead::Vector3f::ex;  // 0x18
    bool mIsEnabled = false;                         // 0x24
};
KSYS_CHECK_SIZE_NX150(EnvInfo, 0x28);

}  // namespace ksys::chm
