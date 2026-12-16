#pragma once

#include <mc/seadJob.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

/// Job that updates the placement manager from a worker thread.
/// NOTE: The deleting destructor and invoke() are implemented by the follow-up task that
/// decompiles the job functions at the original addresses around 0xdcd860.
class CalcPlacementMgrJob : public sead::Job {
public:
    ~CalcPlacementMgrJob() override;
    void invoke() override;
};
KSYS_CHECK_SIZE_NX150(CalcPlacementMgrJob, 0x18);

}  // namespace ksys::frm
