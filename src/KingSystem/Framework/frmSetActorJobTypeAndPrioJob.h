#pragma once

#include <mc/seadJob.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

/// Job that switches the actor job type/priority at a calculation split point.
/// NOTE: The deleting destructor and invoke() are implemented by the follow-up task that
/// decompiles the job functions at the original addresses around 0xdcd9c0.
class SetActorJobTypeAndPrioJob : public sead::Job {
public:
    explicit SetActorJobTypeAndPrioJob(s32 prio) : mPrio(prio) {}
    ~SetActorJobTypeAndPrioJob() override;
    void invoke() override;

private:
    s32 mPrio;  // 0x18
};
KSYS_CHECK_SIZE_NX150(SetActorJobTypeAndPrioJob, 0x20);

}  // namespace ksys::frm
