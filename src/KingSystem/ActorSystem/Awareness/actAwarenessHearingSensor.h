#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensorParam.h"

namespace ksys::act {

/// Only the interface used by AIs is declared here; the rest of the class (and its
/// implementation) is not decompiled yet.
class AwarenessHearingSensor {
    SEAD_RTTI_BASE(AwarenessHearingSensor)
public:
    virtual ~AwarenessHearingSensor() = default;
    virtual bool getParam(AwarenessSensorParam* param) = 0;
};

}  // namespace ksys::act
