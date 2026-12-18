#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Information about a target the AI has noticed: the link to the target actor, its transformation
/// and the position it was last seen at.
struct TargetInfo {
    /* 0x00 */ ksys::act::BaseProcLink* mLink{};
    /* 0x08 */ sead::Matrix34f mMtx = sead::Matrix34f::ident;
    /* 0x38 */ sead::Vector3f mPosition{};
    /* 0x44 */ u8 mFlags{};
};
KSYS_CHECK_SIZE_NX150(TargetInfo, 0x48);

}  // namespace uking::ai
