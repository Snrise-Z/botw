#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensorParam.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"

namespace ksys::act {

/// Only the interface used by AIs is declared here; the rest of the class (and its
/// implementation) is not decompiled yet.
class AwarenessWorrySensor : public AwarenessSensor {
    SEAD_RTTI_OVERRIDE(AwarenessWorrySensor, AwarenessSensor)
public:
    ~AwarenessWorrySensor() override = default;

    virtual bool getParam(AwarenessSensorParam* param) = 0;

    AwarenessSourcePool& getSourcePool() { return mSourcePool; }
    const AwarenessSourcePool& getSourcePool() const { return mSourcePool; }

private:
    /* 0x08 */ AwarenessSourcePool mSourcePool;
};

}  // namespace ksys::act
