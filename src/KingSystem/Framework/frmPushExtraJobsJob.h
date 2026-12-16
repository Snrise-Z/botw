#pragma once

#include <mc/seadJob.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

/// Job that pushes the extra actor jobs and chains itself through the step queues.
class PushExtraJobsJob : public sead::Job {
public:
    ~PushExtraJobsJob() override;
    void invoke() override;
};
KSYS_CHECK_SIZE_NX150(PushExtraJobsJob, 0x18);

}  // namespace ksys::frm
