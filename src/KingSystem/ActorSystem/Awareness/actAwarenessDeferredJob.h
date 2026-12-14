#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Base class of the jobs that the awareness system schedules for execution. Instances are
/// kept in the awareness system's job list.
class AwarenessDeferredJob {
    SEAD_RTTI_BASE(AwarenessDeferredJob)

public:
    virtual ~AwarenessDeferredJob();

    /// Next job in the job list. Managed by the awareness system.
    /* 0x08 */ AwarenessDeferredJob* mNext{};
    /* 0x10 */ u32 _10{};
    /// Whether the job is currently queued in the awareness system's job list.
    /* 0x14 */ u32 mQueued{};
};

}  // namespace ksys::act
