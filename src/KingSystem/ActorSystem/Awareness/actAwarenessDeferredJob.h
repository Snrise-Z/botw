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
    /// Relative execution cost of the job. The awareness system processes queued jobs until the
    /// accumulated cost reaches a fixed budget, so jobs are spread over several updates.
    /* 0x10 */ s32 mCost{};
    /// Whether the job is currently queued in the awareness system's job list.
    /* 0x14 */ u32 mQueued{};
};
KSYS_CHECK_SIZE_NX150(AwarenessDeferredJob, 0x18);

}  // namespace ksys::act
