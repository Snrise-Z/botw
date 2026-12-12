#pragma once

#include <mc/seadJob.h>
#include "KingSystem/ActorSystem/actBaseProcJob.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

/// Job that sets the actor calculation job type and waits for the support threads.
class SplitterJob : public sead::Job {
public:
    explicit SplitterJob(act::JobType type) : mJobType(type) {}
    ~SplitterJob() override;
    void invoke() override;

private:
    ksys::act::JobType mJobType;  // 0x18
};
KSYS_CHECK_SIZE_NX150(SplitterJob, 0x20);

}  // namespace ksys::frm
