#pragma once

#include <mc/seadJob.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

/// Job that forwards its execution to a delegate stored right after the job object.
class DelegateJob : public sead::Job {
public:
    ~DelegateJob() override = default;
    void invoke() override;
};
KSYS_CHECK_SIZE_NX150(DelegateJob, 0x18);

}  // namespace ksys::frm
