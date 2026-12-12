#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys::act {

/// One entry in an awareness sight sensor's list of actors it has spotted.
class AwarenessSightInfo {
public:
    /// Not used by decompiled code yet.
    u8 _0[8];
    /* 0x08 */ ksys::act::BaseProcLink mLink;
};

}  // namespace ksys::act
