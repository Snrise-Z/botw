#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensorParam.h"

namespace ksys::act {

/// Only the interface used by AIs is declared here; the rest of the class (and its
/// implementation) is not decompiled yet.
class AwarenessHearingSensor : public AwarenessSensor {
    SEAD_RTTI_OVERRIDE(AwarenessHearingSensor, AwarenessSensor)
public:
    ~AwarenessHearingSensor() override = default;

    virtual bool getParam(AwarenessSensorParam* param) = 0;
};

}  // namespace ksys::act
