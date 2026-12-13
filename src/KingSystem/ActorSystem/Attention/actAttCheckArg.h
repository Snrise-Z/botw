#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Describes the transform and grab properties used when checking an attention client.
struct AttCheckArg {
    /* 0x00 */ sead::Matrix34f mtx;
    /* 0x30 */ f32 radius;
    /* 0x34 */ bool canGrabHeavy;
    /* 0x35 */ bool isGrab;
    /* 0x36 */ bool isForced;
};
KSYS_CHECK_SIZE_NX150(AttCheckArg, 0x38);

}  // namespace ksys::act
