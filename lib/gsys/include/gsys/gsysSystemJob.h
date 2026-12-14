#pragma once

#include <basis/seadTypes.h>
#include <mc/seadJob.h>

#include "KingSystem/Utils/Types.h"

namespace gsys {

class SystemTask;

/// A job that runs one of the system task's update steps.
class SystemJob : public sead::Job {
public:
    ~SystemJob() override;
    void invoke() override;

private:
    /// The update step this job runs. Only the frame calculation step is implemented.
    s32 mType;  // 0x18
};
KSYS_CHECK_SIZE_NX150(SystemJob, 0x20);

}  // namespace gsys
