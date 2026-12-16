#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Payload of the message that tells a flame ball to attach itself to another actor. The sender
/// is not decompiled yet, so only the fields read by receivers are modeled.
struct BindParam {
    /* 0x00 */ u8 _0[0xc];
    /* 0x0c */ sead::Vector3f mRotOffset;
    /* 0x18 */ u8 _18[0x18];
    /* 0x30 */ sead::SafeString mNodeName;
};
KSYS_CHECK_SIZE_NX150(BindParam, 0x40);

}  // namespace uking::ai
