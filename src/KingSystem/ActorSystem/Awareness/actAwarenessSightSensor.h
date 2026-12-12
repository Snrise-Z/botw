#pragma once

#include <container/seadPtrArray.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensorParam.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSightInfo.h"

namespace ksys::act {

/// Only the interface used by AIs is declared here; the rest of the class (and its
/// implementation) is not decompiled yet.
class AwarenessSightSensor {
    SEAD_RTTI_BASE(AwarenessSightSensor)
public:
    virtual ~AwarenessSightSensor() = default;
    virtual bool getParam(AwarenessSensorParam* param) = 0;

    /// Actors the sensor has spotted.
    /* 0x08 */ sead::PtrArray<AwarenessSightInfo> mInfos;
};

}  // namespace ksys::act
