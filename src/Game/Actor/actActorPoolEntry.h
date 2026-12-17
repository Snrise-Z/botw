#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// One entry of an actor pool. The layout is taken from the (still undecompiled) functions that
/// operate on the pool, so the meaning of the fields is not known yet.
class ActorPoolEntry {
public:
    /* 0x00 */ ksys::act::BaseProcLink mLink;
    /* 0x10 */ f32 _10;
    /* 0x14 */ sead::Matrix34f mMatrix;
    /* 0x44 */ u32 _44;
};
KSYS_CHECK_SIZE_NX150(ActorPoolEntry, 0x48);

}  // namespace uking::act
