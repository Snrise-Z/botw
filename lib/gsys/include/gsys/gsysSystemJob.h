#pragma once

#include <basis/seadTypes.h>
#include <mc/seadJob.h>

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

}  // namespace gsys
