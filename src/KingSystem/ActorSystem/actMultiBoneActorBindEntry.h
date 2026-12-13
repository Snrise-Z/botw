#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// A single bone binding entry: the bound actor plus two bone access keys.
class MultiBoneActorBindEntry {
public:
    MultiBoneActorBindEntry();

    /* 0x00 */ BaseProcLink mLink;
    /* 0x10 */ gsys::BoneAccessKeyEx mKeyA;
    /* 0x48 */ gsys::BoneAccessKeyEx mKeyB;
    /* 0x80 */ sead::Matrix34f mMtx;
    /* 0xb0 */ bool _b0;
};
KSYS_CHECK_SIZE_NX150(MultiBoneActorBindEntry, 0xb8);

}  // namespace ksys::act
