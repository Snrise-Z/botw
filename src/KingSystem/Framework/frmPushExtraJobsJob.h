#pragma once

#include <mc/seadJob.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

/// Job that pushes the extra actor jobs and chains itself through the step queues.
/// NOTE: The deleting destructor and invoke() are implemented by the follow-up task that
/// decompiles the job functions at the original addresses around 0xdcda10.
class PushExtraJobsJob : public sead::Job {
public:
    ~PushExtraJobsJob() override;
    void invoke() override;
};
KSYS_CHECK_SIZE_NX150(PushExtraJobsJob, 0x18);

}  // namespace ksys::frm
